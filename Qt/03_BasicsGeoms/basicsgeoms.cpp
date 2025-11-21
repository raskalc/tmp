#include <QApplication>
#include <qt_openglwidget.h>
#include <vsn_geomsamples.h>
#include <mesh_triangle.h>
#include <mesh.h>
#include <vsn_labelgeometry.h>
#include <vsn_rectanglegeometry.h>
#include <qlogging.h>

#include <vsn_colorarray.h>
#include <vsn_polygongeometry.h>

#include <last.h>

using namespace VSN;

static NodeKey createShapeSegment(GeometryRep* pShapeRep, const MbVector3D& vecMove, const Color& color, SceneSegment* pParent)
{
    SceneSegment* pSegment = new SceneSegment(pShapeRep, pParent);
    if (color.IsValid())
        pSegment->SetColorPresentationMaterial(color);
    pSegment->GetTransform().Move(vecMove);
    return pSegment->GetUniqueKey();
}

int main(int argc, char **argv) 
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Basics geometries");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    GraphicsSceneEnginePtr ptrEngine = std::make_shared<GraphicsSceneEngine>();
    OpenGLContextContainer* pContextContainer = new OpenGLContextContainer;

    QtVision::QtOpenGLSceneWidget glWidget(ptrEngine, pContextContainer);

    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
//    glWidget.graphicsView()->SetRenderMode(rm_Shaded);

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    // 1 Cone
    ::createShapeSegment(GeometryFactory::Instance()->CreateCone(1.5, 1.5), MbVector3D(0.0, 4.0, -1.5), Color(255, 0, 0), pTopSegment);
    // 2 Cylinder
    ::createShapeSegment(GeometryFactory::Instance()->CreateCylinder(1.5, 1.5), MbVector3D(-5.0, 4.0, -1.5), Color(0, 190, 0), pTopSegment);
    // 3 Box
    ::createShapeSegment(GeometryFactory::Instance()->CreateBox(2.5, 2.5, 2.5), MbVector3D(5.0, -4.0, 0.0), Color(0, 0, 180), pTopSegment);
    // 4 Rectangle
    ::createShapeSegment(GeometryFactory::Instance()->CreateRectangle(2.5, 2.5), MbVector3D(0.0, -4.0, 0.0), Color(0, 100, 180), pTopSegment);
    // 5 Sphere
    NodeKey key = ::createShapeSegment(GeometryFactory::Instance()->CreateSphere(1.5f, 15.0f), MbVector3D(-5.0, -4.0, 0.0), Color(100, 100, 180), pTopSegment);
#if 0
    RenderObject* obj = glWidget.sceneContent()->GetContainer()->GetObjectById(key);
    obj->SetPolygonMode(bm_Front_and_Back, pm_Line);
#endif
    // 6 Rectangle
    ::createShapeSegment(GeometryFactory::Instance()->CreateRectangle(2.5, 2.5), MbVector3D(5.0, 4.0, 0.0), Color(200, 100, 180), pTopSegment);

    // 6 Rectangle - offset
    GeometryRep* pShapeRep = new GeometryRep();
    RectangleGeometry* pGeometry = new RectangleGeometry();
    pGeometry->SetSize(2.5, 2.5);
    pGeometry->SetFaceOffset(-1.f, -1.f);
    pGeometry->ReplaceMainMaterial(new Material(Color(0, 255, 0)));
    pShapeRep->AddGeometry(pGeometry);

    pGeometry = new RectangleGeometry();
    pGeometry->SetSize(3.5, 2.5);
//    pGeometry->SetFaceOffset(1.f, 1.f);
    pGeometry->ReplaceMainMaterial(new Material(Color(255, 0, 0)));
    pShapeRep->AddGeometry(pGeometry);
    ::createShapeSegment(pShapeRep, MbVector3D(0.0, 0.0, 0.0), Color(), pTopSegment);

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    QtVision::setWindowPosition(glWidget);
    glWidget.show();
    glWidget.ZoomToFit();

    return app.exec();
}
