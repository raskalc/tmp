#include <mesh.h>
#include <surface.h>
#include <space_instance.h>

#include <vsn_mathrepresentation.h>
#include <vsn_scenecontent.h>
#include <qt_openglwidget.h>

#include <vsn_gridgeometry.h>
#include <vsn_segmentfeatures.h>

#include <last.h>

using namespace VSN;

///////////////////////////////////////////////////////////////////////////////
//
// 
//
///////////////////////////////////////////////////////////////////////////////
class SceneView : public QtVision::QtOpenGLSceneWidget
{
public:
    explicit SceneView(QWidget* parent = nullptr);
private:
    void prepareLayers();
    void createScene();
    virtual void initializeGL();
public:
    SceneSegment * m_pTriad   = nullptr;
    SceneSegment * m_editObj = nullptr;
};

//-----------------------------------------------------------------------------
// 
// ---
SceneView::SceneView(QWidget* pParent)
    : QtVision::QtOpenGLSceneWidget(pParent)
{
    prepareLayers();
    createScene();
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneView::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    mainLight()->SetDoubleSided(true);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 400.0));
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
}

//-----------------------------------------------------------------------------
// 
// ---
static SceneSegment* CreateSceneSegmentRef(GeometryRep* rep, const Vector3DF& move, SceneSegment* pParent = nullptr)
{
    SceneSegment* pSegment  = new SceneSegment(new SceneSegmentData(rep), pParent);
    pSegment->GetTransform().Move(move);
    return pSegment;
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneView::prepareLayers()
{
    // Gui layer lighting
    std::shared_ptr<Light> pLight(new Light());
    pLight->SetAmbientColor(Color(0.15f, 0.15f, 0.15f, 1.0f));
    pLight->SetDiffuseColor(Color(1.0f, 1.0f, 1.0f, 1.0f));
    pLight->SetSpecularColor(Color(0.0f, 0.0f, 0.0f, 1.0f));
    pLight->SetPosition(Point3DF{ 0.0, 0.0, 1.0 });


    RenderLayerSettings edit_layer;
    edit_layer.m_pMaterial.reset(new Material(Color(227, 66, 52)));
    edit_layer.m_pMaterial->SetOpacity(0.75);

    RenderLayerSettings gui_layer;
    gui_layer.m_mode = rm_Shaded;
    gui_layer.m_lighting.m_enable = LayerEnableParam::on;
    gui_layer.m_lighting.m_lightsources.push_back(pLight);

    graphicsView()->GetGraphicsScene()->SetRenderLayerSettings(1, edit_layer);
    graphicsView()->GetGraphicsScene()->SetRenderLayerSettings(2, gui_layer);
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneView::createScene()
{
    SceneSegment* rootSegment = sceneContent()->GetRootSegment();
    // create a grid on the XY plane.
    GridGeometry* grid = new GridGeometry(GridGeometry::XYPlane, *viewport());
    // show grid always
    grid->SetFirstAxisColor(Color(200, 50, 50));
    grid->SetSecondAxisColor(Color(50, 200, 50));
    // add grid to scene
    new SceneSegment(new GeometryRep(grid), rootSegment);
    // add boxes to scene
    BoxRep* pRep = GeometryFactory::Instance()->CreateBox(30, 30, 30);

    CreateSceneSegmentRef(pRep, Vector3DF(-25, -25, 0), rootSegment);
    CreateSceneSegmentRef(pRep, Vector3DF(25, -25, 0), rootSegment);
    m_editObj = CreateSceneSegmentRef(pRep, Vector3DF(-25, 25, 0), rootSegment);

    // set layer of the latest box
    m_editObj->SetRenderLayer(1, false);

    // create a non-scalable axises and move them to the top layer
    auto triadRep = GeometryFactory::Instance()->CreateTriad();
    m_pTriad = new SceneSegment(triadRep, rootSegment);
    m_pTriad->SetRenderLayer(2);
    m_pTriad->AddFeature(new Features::NoScalable());
}

/**/
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("RenderLayers");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;
    SceneView view;
    // Show window
    QtVision::setWindowPosition(view);
    view.show();
    return app.exec();
}


