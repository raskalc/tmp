#include "sectionplane.h"
#include <vsn_geomsamples.h>
#include <vsn_texture2d.h>
#include <qt_resstream.h>
#include <vsn_segmentfeatures.h>
#include <qlogging.h>
#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
SectionPlaneEditor::SectionPlaneEditor()
    : m_model(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
#if VSN_ON_SELECTION
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
#endif
    , m_angle1(90.0)
    , m_angle2(90.0)
    , m_offset(-30.0)
    , m_controller(nullptr)
{
    QFile file(":/res/sectionplane.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray dyteData = file.readAll();
    if (m_model = m_pSceneGenerator->LoadModel(dyteData.constData(), dyteData.length()))
    {
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &SectionPlaneEditor::slotFinishBuildRep);
        m_pSceneGenerator->CreateSceneSegment(m_model, pTopSegment);
        m_pSceneGenerator->StartBuildGeometry();
    }

    SceneSegment* segCube = new SceneSegment(GeometryFactory::Instance()->CreateBox(40, 40, 40), sceneContent()->GetRootSegment());
    segCube->AddFeature(new Features::SectionPlanes(693));
    segCube->GetTransform().Move(MbVector3D(0.0, -30.0, 0.0));

    graphicsScene()->GetMainLight()->SetType(Light::DirectionLight);
    m_material.reset(new Material());

    auto tool = graphicsScene()->GetCuttingTool();
    for (size_t i = 0, c = GetSectionPlanesCount(); i < c; ++i)
    {
        auto id = tool->AddSectionPlane(MbPlacement3D(MbCartPoint3D(-30,-30,-30), MbVector3D(0,1,0)));
        m_planes.emplace_back(id);
        tool->SetEnable(id, i == 0);
    }
    
    m_curIdPlane = m_planes[0];
    tool->SetSurfaceMaterial(m_curIdPlane, m_material);
    tool->EnableInteractiveMode(m_curIdPlane, true);

    // create controller for scene section plane
    m_controller = new Controller(graphicsScene());
    m_controller->SetSectionPlaneID(m_curIdPlane);
    m_controller->SetControllerView(defaultView);
    m_controller->Show();
    Object::Connect(m_controller, &Controller::signalUpdate, this, &SectionPlaneEditor::updateWidget);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
#if VSN_ON_SELECTION
    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(objectPickSelection());
    m_ptrSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    m_ptrSelectManager->SetDynamicHighlighting(true);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
#endif
    QtVision::createProcessesCameraControls(graphicsEngine());
    headToolbar(true);
    updateState();
}

//-----------------------------------------------------------------------------
// 
// ---
SectionPlaneEditor::~SectionPlaneEditor()
{
    VSN_DELETE_AND_NULL(m_controller);
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    mainLight()->SetDoubleSided(true);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 25.0));
    graphicsView()->SetSmoothTransition(true);
    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    if (pMarker) pMarker->SetEnabled(true);

    // load texture after init gl
    QtVision::QtResStream stream(":/res/captexture.png");
    std::unique_ptr<Texture2D> texture(new Texture2D(Image(stream)));
    texture->SetWrap(TextureWrap::Repeat, TextureWrap::Repeat);
    texture->SetFilters(TextureFilter::LinearLinear, TextureFilter::Linear);
    m_material->SetTexture(texture.release());
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    m_controller->UpdateControllerWidget();
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::enableChanged(int enable)
{
    graphicsScene()->GetCuttingTool()->SetEnable(m_curIdPlane, !!enable);
    update();
}

void SectionPlaneEditor::closeChanged(int close)
{
    graphicsScene()->GetCuttingTool()->CloseSectionPlane(m_curIdPlane, !!close);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::invertChanged(int invert)
{
    graphicsScene()->GetCuttingTool()->Invert(m_curIdPlane, !!invert);
    m_controller->UpdateControllerWidget();
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::planeSelect(int val)
{
    auto tool = graphicsScene()->GetCuttingTool();
    tool->SetSurfaceMaterial(m_curIdPlane, nullptr);
    tool->EnableInteractiveMode(m_curIdPlane, false);

    m_curIdPlane = m_planes[val];

    tool->GetParams(m_curIdPlane, m_angle1, m_angle2, m_offset);
    tool->SetSurfaceMaterial(m_curIdPlane, m_material);
    tool->EnableInteractiveMode(m_curIdPlane, true);

    m_controller->SetSectionPlaneID(m_curIdPlane);
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::controllerChanged(bool state)
{    
    if (state)
        m_controller->SetControllerView(defaultView);
    else
    {
        //if the user selected a change without a controller, update the input fields
        m_controller->SetControllerView(Controller::NoneCtrl);
        getParameters();
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::freeSectionChanged(bool state)
{
    if (state)
    {
        defaultView = Controller::xyzCtrl;
        m_controller->SetControllerView(defaultView);
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::offsetSectionChanged(bool state)
{
    if (state)
    {
        defaultView = Controller::directCtrl;
        m_controller->SetControllerView(defaultView);
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::getParameters()
{
    //updating values parameters of the section plane
    auto tool = graphicsScene()->GetCuttingTool();
    tool->GetParams(m_curIdPlane, m_angle1, m_angle2, m_offset);

    //send a signal to redraw the parameter editors
    emit updateParameters();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::updateState()
{ 
    MbVector3D normal(1.0, m_angle1*M_DEGRAD, m_angle2*M_DEGRAD);
    SphericalToCartesian(normal.x, normal.y, normal.z);
    
    MbPlacement3D place(MbCartPoint3D(),normal);
    place.Move(place.GetAxisZ()*m_offset);

    graphicsScene()->GetCuttingTool()->Init(m_curIdPlane, place);

    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::offsetChanged(double val)
{
    m_offset = val;
    updateState();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::angleA1Changed(double val)
{
    m_angle1 = val;
    updateState();
}

//-----------------------------------------------------------------------------
// 
// ---
void SectionPlaneEditor::angleA2Changed(double val)
{
    m_angle2 = val;
    updateState();
}

//-----------------------------------------------------------------------------
// 
// ---
bool SectionPlaneEditor::IsEnabled() const
{
    return graphicsScene()->GetCuttingTool()->IsEnabled(m_curIdPlane);
}

//-----------------------------------------------------------------------------
// 
// ---
bool SectionPlaneEditor::IsClosed() const
{
    return graphicsScene()->GetCuttingTool()->IsClosedSectionPlane(m_curIdPlane);
}

//-----------------------------------------------------------------------------
// 
// ---
bool SectionPlaneEditor::IsInverted() const
{
    return graphicsScene()->GetCuttingTool()->IsInverted(m_curIdPlane);
}
