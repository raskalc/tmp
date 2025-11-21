#include "openscene.h"
#include <QFileDialog>
#include <QToolButton>
#include <QMessageBox>

#include <mesh.h>
#include <attr_color.h>
#include <conv_predefined.h>
#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>

#include <vsn_triadrep.h>
#include <vsn_renderstatistics.h>
#include <qt_aboutscenewidget.h>
#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
OpenScene::OpenScene(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_bCheckingBodies(false)
    , m_ptrModel(nullptr)
    , m_pSegModel(nullptr)
    , m_pProcessCamera(nullptr)
    , m_pSceneGenerator(nullptr)
#if SELECT_MANAGER
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
#endif
{
    // initialization of camera zoom control with special parameters
#if !SELECT_MANAGER
    PrCameraZoomMove* pProcessZoom = new PrCameraZoomMove(graphicsScene(), sceneCont ent()->GetRootSegment());
    pProcessZoom->SetMouseButtonsActivate({VSN::mb_LButton});
    pProcessZoom->SetKeyboardButtonsActivate({VSN::kc_Shift});
    pProcessZoom->SetActivationIfKeyPressed(true);
#endif
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom | QtVision::pt_Rotate;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);
}

//-----------------------------------------------------------------------------
// 
// ---
OpenScene::~OpenScene()
{
    VSN_DELETE_AND_NULL(m_pProcessCamera);
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
// 
// ---
void OpenScene::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(100.0, -1.0, -100.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);

    // Render Statistics
    setAboutSceneWidget(new QtVision::QtAboutSceneWidget(this));
    RenderStatistics::SetActivation(true);

    GlobalFlags::SetPixelCullingEnabled(true);
    GlobalFlags::SetFaceCulling(CullFaces::Back);
//    GlobalFlags::SetPixelCullingOrientedBoundBox(true);
    graphicsView()->SetOrientationUpVector(Vector3DF::yAxis);
//    viewport()->GetCamera()->SetUpVector(Vector3DF::xAxis);

    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->SetPixelCullingSize(35);
    mainLight()->SetDoubleSided(false);

#if 1  //Enable old representing OrientationMark view
    if(OrientationMarker* pMarker = graphicsView()->GetOrientationMarker())
    {
        uint nFactor = 2;
        uint a, b, c, d, e, f,h;
        pMarker->GetRepOptionTriad(a, b, c, d, e, f, h);
        pMarker->SetRepOptionTriad(nFactor *a, nFactor *b, nFactor * c, nFactor *d, nFactor * e, nFactor * f, nFactor * h);
//        pMarker->SetEnabled(false);
    }
# else 
    if (OrientationMarker* pMarker = graphicsView()->GetOrientationMarker())
    {
        pMarker->SetStyle(OrientationMarker::Style::BoxMarker);
        pMarker->SetEnabled(true);
    }
#endif

#if SELECT_MANAGER
    // надо написать manager для процессов
    ObjectPickSelection* pPickSelection = objectPickSelection();
    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(pPickSelection);
    m_ptrSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    m_ptrSelectManager->SetDynamicHighlighting(true);

    m_ptrSelectManager->SetBodySelectionEnabled(true);
//    m_ptrSelectManager->SetFaceSelectionEnabled(true);
//    m_ptrSelectManager->SetEdgeSelectionEnabled(true);
//    m_ptrSelectManager->SetVertexSelectionEnabled(true);

    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);

    PrFindSelectArea* pFindArea = new PrFindSelectArea(graphicsScene());
    // сочетание клавиш мыши по умолчанию установлено {VSN::mb_LButton, (VSN::mb_LButton | VSN::mb_Control)}
    pFindArea->SetMouseButtonsActivate({VSN::mb_LButton,
        (VSN::mb_LButton | VSN::mb_Control), // Multi (-oldObject +newObject)
        (VSN::mb_LButton | VSN::mb_Shift)}); // Multi (+oldObject)
    Object::Connect(pFindArea, &PrFindSelectArea::signalToResetPreselectedObjects, m_ptrSelectManager.get(),
        &SelectionManager::slotUnselectAll);
    objectPickSelection()->AddFindProcess(pFindArea);
#endif

}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::slotOpenModel()
{
#if 0
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    LinearDimensionRep* m_pLinearDimensionRep = GeometryFactory::Instance()->CreateLinearDimension();
    SceneSegment* m_pSegment = new SceneSegment(m_pLinearDimensionRep);
    pTopSegment->AddSegment(m_pSegment);

    Camera* pCamera = viewport()->GetCamera();

    MbCartPoint3D m_point1(0, 0, 0);
    MbCartPoint3D m_point2(0, 50, 0);
    MbVector3D v = m_point2 - m_point1;
    MbVector3D vv = v | pCamera->GetForward();
    MbPlane pl(m_point1, v, vv);

    m_pLinearDimensionRep->SetMeasuredGeometry(m_point1, m_point2, pl);

//    m_files << "D:/Models/Select/Tor_0.x_t";
//    m_files << "D:/Models/Select/Tor_1.x_t";
//    m_files << "D:/Models/Select/Tor_2.x_t";
//    m_files << "D:/Models/Select/Tor_3.x_t";
//    m_files << "D:/C3DLabs/Models/Select/Cubes.c3d";
#else
    const QString lastUserPath;
    QStringList filters = QtVision::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    m_files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters);
#else 
    m_files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif

#endif // 0
    openModel();
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::slotSaveModel()
{
    if (m_ptrModel == nullptr)
        return;
    const QString lastUserPath;
    QStringList filters = QtVision::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Model"), lastUserPath, oneLineFilters);
#else 
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Model"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (!fileName.isEmpty())
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        MbeConvResType readRes = cnv_Success;
        readRes = c3d::ExportIntoFile(*m_ptrModel, c3d::WToPathstring(fileName.toStdWString()));
        if (readRes != cnv_Success)
            vsnWarning("Model write error");
        QApplication::restoreOverrideCursor();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::openModel()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    if (m_files.count() > 0)
    {
        if (m_files.size() == 1)
            setWindowTitle(QObject::tr("Open Scene") + " - " + m_files[0] );
        else
            setWindowTitle(QObject::tr("Open Scene"));

        emit setVisibleProgress(true);
        if (m_pSegModel != nullptr)
        {
            pTopSegment->RemoveSegment(m_pSegModel);
            VSN_DELETE_AND_NULL(m_pSegModel);
        }
        if (m_ptrModel != nullptr)
            m_ptrModel.reset();
    }
    else
        return;
    if (m_ptrModel != nullptr)
        Q_ASSERT(false);

    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    loadFiles(m_files);
    createScene();
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::reopenModel()
{ openModel(); }

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::loadFiles(const QStringList& files)
{
    m_ptrModel = new MbModel();
    emit setProgressRange(0, files.count());
    for (int i = 0, count = files.count(); i < count; ++i)
    {
        QString fileName = files.at(i);
        if (fileName.isEmpty())
            continue;

        MbModel model;
        ConvConvertorProperty3D convProperties;
        convProperties.enableAutostitch = true;
        convProperties.autostitchPrecision = Math::visualSag;
        convProperties.fileName = c3d::WToPathstring(fileName.toStdWString());
        if (c3d::ImportFromFile(model, c3d::WToPathstring(fileName.toStdWString()), &convProperties, nullptr) == cnv_Success)
        {
            for (MbModel::ItemIterator iter = model.Begin(), last = model.End(); iter != last; ++iter)
                m_ptrModel->AddItem(*(*iter));
        }
        if (count == 1)
            m_ptrModel->AttributesAssign(model);
        emit buildProgress(i);
    }
    emit resetProgress();
    emit setVisibleProgress(false);
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::createScene()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    m_pSceneGenerator = new SceneGenerator();
#if 0
    MbModel* model = m_pSceneGenerator->ModelOptimization(m_ptrModel);
    ::ReleaseItem(m_ptrModel);
    m_ptrModel = model;
    ::AddRefItem(m_ptrModel);
#endif
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &OpenScene::slotFinishBuildRep);
    m_pSegModel = m_pSceneGenerator->CreateSceneSegment(m_ptrModel, pTopSegment, m_bCheckingBodies, false);
    m_pSceneGenerator->StartBuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
float OpenScene::smoothTransitionDuration() const
{ return graphicsView()->GetSmoothTransitionDuration(); }

//-----------------------------------------------------------------------------
// 
// ---
void OpenScene::updateNavigation()
{
    bool bEnabled = vobject_cast<PrCameraZoomBox*>(m_pProcessCamera) != nullptr && m_pProcessCamera->IsEnabled();
    emit setZoomBoxChecked(bEnabled);
    bEnabled = vobject_cast<PrCameraOrbit*>(m_pProcessCamera) != nullptr && m_pProcessCamera->IsEnabled();
    emit setRotateChecked(bEnabled);
}

//-----------------------------------------------------------------------------
// 
// ---
void OpenScene::slotFinishBuildRep()
{
    QApplication::restoreOverrideCursor();
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    bool zoomFit = true;
    c3d::AttrVector attrsVec12, attrsVec3, attrsDouble;
    m_ptrModel->GetCommonAttributes(attrsVec12, c3d::c3dStr_SavedViewPlacement, at_DoubleVectorAttribute);
    if (attrsVec12.size()) 
    {
        MbDoubleVectorAttribute* vecAttr = static_cast<MbDoubleVectorAttribute*>(*attrsVec12.begin());
        const std::vector<double>& values = vecAttr->GetValue();
        if (values.size() == 12)
        {
            MbPlacement3D place;
            place.SetOrigin(MbCartPoint3D(values[0], values[1], values[2]));
            place.SetAxisX(MbVector3D(values[3], values[4], values[5]));
            place.SetAxisY(MbVector3D(values[6], values[7], values[8]));
            place.SetAxisZ(MbVector3D(values[9], values[10], values[11]));

            viewport()->GetCamera()->SetPosition({ 0.0f, 0.0f, 100.0f });
            viewport()->GetCamera()->SetPositionTarget({ 0.0f, 0.0f, 0.0f });
            viewport()->GetCamera()->SetUpVector(Vector3DF::yAxis);
            viewport()->GetCamera()->SetDefaultUpVector(Vector3DF::yAxis);
            viewport()->GetCamera()->Transform(place.GetMatrixFrom());
        }
    }
    m_ptrModel->GetCommonAttributes(attrsVec3, c3d::c3dStr_SavedViewUpVector, at_DoubleVectorAttribute);
    if (attrsVec3.size()) 
    {
        MbDoubleVectorAttribute* vecAttr = static_cast<MbDoubleVectorAttribute*>(*attrsVec3.begin());
        const std::vector<double>& values = vecAttr->GetValue();
        if (values.size() == 3)
            viewport()->GetCamera()->SetUpVector(MbVector3D(values[0], values[1], values[2]));
    }
    m_ptrModel->GetCommonAttributes(attrsDouble, c3d::c3dStr_SavedViewScale, at_DoubleAttribute);
    if (attrsDouble.size()) 
    {
        MbDoubleAttribute* doubleAttr = static_cast<MbDoubleAttribute*>(*attrsDouble.begin());
        viewport()->SetScale(doubleAttr->GetValue());
        zoomFit = false;
    }
    if (zoomFit)
        viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::slotFinishProcessCamera()
{
    if (m_pProcessCamera != nullptr)
        m_pProcessCamera->SetEnabled(false);

    objectPickSelection()->SetHoverEnabled(true);
    auto lst = objectPickSelection()->GetFindProcesses();
    for (PrBasicFindSelect* it : lst)
        it->SetEnabled(true);
    updateNavigation();
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::runProcessNavigation()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    slotFinishProcessCamera();
    QObject* button = sender();
    ProcessType value = static_cast<ProcessType>(button->property("Navigation").toInt());
    switch (value)
    {
        case ZoomBox:
        {
            PrCameraZoomBox* pProcessCamera = new PrCameraZoomBox(graphicsView(), graphicsScene(), graphicsEngine()->GetTopEssence());
            Object::Connect(pProcessCamera, &PrCameraZoomBox::signalDeactivated, this, &OpenScene::slotFinishProcessCamera);
            objectPickSelection()->SetHoverEnabled(false);
            auto lst = objectPickSelection()->GetFindProcesses();
            for (PrBasicFindSelect* it : lst)
                it->SetEnabled(false);
            m_pProcessCamera = pProcessCamera;
            break;
        }
        case Rotate:
        {
            PrCameraOrbit* pProcessCamera = new PrCameraOrbit(graphicsScene(), graphicsEngine()->GetTopEssence());
            Object::Connect(pProcessCamera, &PrCameraOrbit::signalDeactivated, this, &OpenScene::slotFinishProcessCamera);
            pProcessCamera->SetMouseButtonsActivate({ VSN::mb_LButton });
            objectPickSelection()->SetHoverEnabled(false);
            auto lst = objectPickSelection()->GetFindProcesses();
            for (PrBasicFindSelect* it : lst)
                it->SetEnabled(false);
            m_pProcessCamera = pProcessCamera;
            break;
        }
        default:
            break;
    }
    updateNavigation();
}

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::slotSmoothTransitionChanged(bool state)
{ graphicsView()->SetSmoothTransition(state); }

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::slotSmoothTransitionDurationChanged(double duration)
{ graphicsView()->SetSmoothTransitionDuration(static_cast<float>(duration)); }

//-----------------------------------------------------------------------------
//
// ---
void OpenScene::slotCheckingBodies(int state)
{
    m_bCheckingBodies = (state == Qt::Checked);
    reopenModel();
}

