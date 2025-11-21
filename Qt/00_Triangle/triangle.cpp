#include <QApplication>
#include <QWidget>
#include <QFileDialog>
#include <qt_openglwidget.h>
#include <conv_exchange_settings.h>
#include <conv_model_exchange.h>
#include <qlogging.h>

#include <last.h>

using namespace VSN;
using namespace c3d;

int main(int argc, char **argv) 
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Triangle");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QtVision::QtOpenGLSceneWidget glWidget;

    glWidget.mainLight()->SetType(Light::PointLight);
    glWidget.mainLight()->SetDoubleSided(true);

    glWidget.graphicsView()->GetOrientationMarker()->SetVisible(false);
    glWidget.viewport()->SetBackgroundColour(Color(255, 255, 255));

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    MeshGeometry* mesh = new MeshGeometry();
    mesh->SetActiveColorVertex(true);

    std::vector<float> vertices = { -0.6f, -0.6f, 0.0f, 0.6f, -0.6f, 0.0f, 0.0f, 0.6f, 0.0f };
    std::vector<float> normals = { 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f };
    std::vector<float> colors = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 0.0f, 1.0f,  0.0f };
    mesh->AddVertices(vertices);
    mesh->AddNormals(normals);
    mesh->AddColors(colors);

    std::vector<GLuint> index;
    index.push_back(0); index.push_back(1); index.push_back(2);
    Material* pMaterial = mesh->HasMaterial() ? mesh->GetHeadMaterial() : new Material();
    mesh->AddTriangles(TrianglesStrip, pMaterial, index);
    mesh->CloseMesh();
    new SceneSegment(new GeometryRep(mesh), pTopSegment);
    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.viewport()->ZoomToFit(glWidget.sceneContent()->GetBoundingBox());
    QtVision::setWindowPosition(glWidget);
    glWidget.show();
    return app.exec();
}
