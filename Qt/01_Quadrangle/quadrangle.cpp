#include <QApplication>
#include <qt_openglwidget.h>
#include <vsn_geomsamples.h>
#include <mesh_triangle.h>
#include <mesh.h>
#include <qlogging.h>
#include <last.h>

using namespace VSN;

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

    QtVision::QtOpenGLSceneWidget glWidget;
    glWidget.mainLight()->SetType(Light::PointLight);
    glWidget.mainLight()->SetDoubleSided(true);

    glWidget.graphicsView()->GetOrientationMarker()->SetVisible(false);
    glWidget.viewport()->SetBackgroundColour(Color(255, 255, 255));

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    MbMesh* mesh = new MbMesh(true); // Create a grid.
    ::AddRefItem(mesh); // Plot reference counter.
    MbGrid * grid = mesh->AddGrid(); // Create a triangulation.
    MbCartPoint3D p0, p1, p2, p3;
    MbVector3D vectX(20, 0, 0), vectY(0, 20, 0);
    size_t i, j, iCount, jCount;
    uint lenX = 6; // The number of points in row X.
    uint lenY = 5; // Number of lines.
    uint v1, v2, v3, v4;

    // Fill the triangulation with vertices (5 х 6).
    for (i = 0, iCount = lenY; i < iCount; i++) 
    { // Vertex rows by X.
        p1 = p0;
        p1.Add(vectY, (double)i);
        for (j = 0, jCount = lenX; j < jCount; j++) 
        { // Vertexes in a row.
            p2 = p1;
            p2.Add(vectX, (double)j);
            grid->AddPoint(p2);
            Color clr(rand() % 254, rand() % 254, rand() % 254);
            grid->AddColor(clr.GetRedF(), clr.GetGreenF(), clr.GetBlueF(), 1.0f);
        }
    }

    // Fill the triangulation with quadrangles (4 х 5).
    for (i = 0, iCount = lenY - 1; i < iCount; i++) 
    { // Vertex rows by X
        uint k = lenX * (uint)i;
        for (j = 0, jCount = lenX - 1; j < jCount; j++) 
        { // Rows of vertexes by Y
            v1 = k + (uint)j; // Vertex number.
            v2 = v1 + 1;      // Vertex number.
            v3 = v2 + lenX; // Vertex number.
            v4 = v1 + lenX; // Vertex number.
            MbQuadrangle quad(v1, v2, v3, v4, true);
            grid->AddQuadrangle(quad); // Adding a quadrilateral to the triangulation
        }
    }

    MathRepresentation* geometry = new MathRepresentation();
    geometry->SetBuildType(CommandType::Synchronous);
    geometry->SetMathItem(mesh);
    ((MathGeometry*)geometry->GetGeomAt(0))->SetActiveColorVertex(true);
    SceneSegment* pSegment = new SceneSegment(geometry);
    pTopSegment->AddSegment(pSegment);
    ::ReleaseItem(mesh);

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.viewport()->ZoomToFit(glWidget.sceneContent()->GetBoundingBox());

    QtVision::setWindowPosition(glWidget);
    glWidget.show();

    return app.exec();
}
