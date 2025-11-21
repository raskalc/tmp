#include "modelloading.h"
#include <QFile>

#include <qt_aboutscenewidget.h>
#include <vsn_renderstatistics.h>
#include <vsn_segmentfeatures.h>
#include <vsn_objectmap.h>
#include <last.h>

/* ModelLoading */
ModelLoading::ModelLoading()
    : m_model(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
{
    QFile file(":/res/model.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray byteData = file.readAll();
    m_model = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length());

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    PrCameraRelativeOrbit* pProcessCamera = new PrCameraRelativeOrbit(graphicsScene(), pTopSegment);
    // in order to activate the PrCameraRelativeOrbit process, you must press the left mouse button and hold down the "Control" key
    pProcessCamera->SetMouseButtonsActivate({ VSN::mb_LButton });
    pProcessCamera->SetKeyboardButtonsActivate({ VSN::kc_Control });
    pProcessCamera->SetActivationIfKeyPressed(true);

    // initialization of camera zoom control with special parameters
    PrCameraZoom* pProcessZoom = new PrCameraZoomMove(graphicsScene(), pTopSegment);
    pProcessZoom->SetMouseButtonsActivate({ VSN::mb_LButton });
    pProcessZoom->SetKeyboardButtonsActivate({ VSN::kc_Shift });
    pProcessZoom->SetActivationIfKeyPressed(true);

    QtVision::createProcessesCameraControls(graphicsEngine(), { QtVision::pt_Zoom | QtVision::pt_Orbit | QtVision::pt_Pan });
    ObjectPickSelection* pickSelection = objectPickSelection(); pickSelection->SetHoverEnabled(true);
#if VSN_SETTING_RELATIVE_ORBITPOINT
    Object::Connect(pProcessCamera, &PrCameraRelativeOrbit::signalPrepareRotate, this, &ModelLoading::slotPrepareRotate);
#else
    Object::Connect(pickSelection, &ObjectPickSelection::ObjectHoverMove, (PrCameraRelativeOrbit*)pProcessCamera, &PrCameraRelativeOrbit::slotObjectHoverMove);
#endif
}

//-----------------------------------------------------------------------------
//
// ---
ModelLoading::~ModelLoading()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
}

//-----------------------------------------------------------------------------
//
// ---
float ModelLoading::smoothTransitionDuration() const
{ return graphicsView()->GetSmoothTransitionDuration(); }

//-----------------------------------------------------------------------------
//
// ---
void ModelLoading::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->SetPixelCullingSize(25);
    mainLight()->SetPosition(100.0f, 100.0f, 100.0f);
    mainLight()->SetDoubleSided(false);

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0f, -1.0f, -1.0f);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);

//    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    GlobalFlags::SetFaceCulling(CullFaces::Back);

    // Render Statistics
    setAboutSceneWidget(new QtVision::QtAboutSceneWidget(this));
    RenderStatistics::SetActivation(true);

    emit buildMesh(false);
    emit setVisibleBar(true);
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    QApplication::setOverrideCursor(Qt::WaitCursor);

    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &ModelLoading::slotFinishBuildRep);
    Object::Connect(pProgressBuild, &ProgressBuild::ValueModified, this, &ModelLoading::slotValueChanged);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    if (pMarker) pMarker->SetStyle(OrientationMarker::Style::BoxMarker);
    if (pMarker) pMarker->SetEnabled(true);
    m_pSceneGenerator->CreateSceneSegment(m_model, pTopSegment);
    emit setRange(pProgressBuild->GetMinimum(), pProgressBuild->GetMaximum());
    m_pSceneGenerator->StartBuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
void ModelLoading::slotFinishBuildRep()
{
    slotBuildAllCompleted();
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    QApplication::restoreOverrideCursor();
    update();
}

//-----------------------------------------------------------------------------
// change rendering quality
// ---
void ModelLoading::accuracyChanged(double accuracy)
{
    emit buildMesh(false);
    emit setVisibleBar(true);
    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &ModelLoading::slotBuildAllCompleted);
    Object::Connect(pProgressBuild, &ProgressBuild::ValueModified,     this, &ModelLoading::slotValueChanged);

    auto ptrRenderContainer = sceneContent()->GetContainer();
    Q_ASSERT(ptrRenderContainer != nullptr);
    auto lstObject =  ptrRenderContainer->GetVisibleObjects();
    for (auto it : lstObject)
    {
        RenderObject* object = it;
        for (size_t index = 0, count = object->GetGeometryCount(); count != index; ++index)
        {
            if (MathGeometry* pGeometry = vobject_cast<MathGeometry*>(object->GetGeometryByIndex(index)))
            {
                pProgressBuild->AppendGeometry(pGeometry);
                pGeometry->SetVisualSag(accuracy, false/*bRebuildMesh*/);
            }
        }
    }
    emit setRange(pProgressBuild->GetMinimum(), pProgressBuild->GetMaximum());
    m_pSceneGenerator->StartBuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
void ModelLoading::slotBuildAllCompleted()
{
    update();
    emit buildMesh(true);
    emit resetBar();
    emit setVisibleBar(false);
}

//-----------------------------------------------------------------------------
//
// ---
void ModelLoading::slotValueChanged(int val)
{ emit progressBuild(val); }

//-----------------------------------------------------------------------------
//
// ---
#if VSN_SETTING_RELATIVE_ORBITPOINT
void ModelLoading::slotPrepareRotate(MbCartPoint3D& pnt)
{
    if (SceneSegment* pTopSegment = vobject_cast<SceneSegment*>(graphicsEngine()->GetTopEssence()))
        pnt.Init(pTopSegment->GetBoundingBox().Centre());
}
#endif
//-----------------------------------------------------------------------------
//
// ---
void ModelLoading::slotSmoothTransitionChanged(bool state)
{ graphicsView()->SetSmoothTransition(state); }

//-----------------------------------------------------------------------------
//
// ---
void ModelLoading::slotSmoothTransitionDurationChanged(double duration)
{ graphicsView()->SetSmoothTransitionDuration(static_cast<float>(duration)); }
