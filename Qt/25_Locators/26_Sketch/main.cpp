#include <QApplication>
#include <QSurfaceFormat>
#include <QFile>

#include <vsn_application.h>

#include <qt_openglwidget.h>
#include <qfontdatabase.h>
#include "qexampletools.h"

#include <vsn_mathsketchgeometry.h>
#include <vsn_prchangewidget.h>
#include <vsn_gridgeometry.h>
#include <cur_line3d.h>

#include "editor.h"
#include "view.h"

#include <last.h>

//-----------------------------------------------------------------------------
//
// ---
ObjectList<MathSketch*> InitScene(SceneContent& scene, Viewport& viewport)
{
    // Create grid
    GridGeometry* pGrid = new GridGeometry(GridGeometry::XYPlane, viewport);
    pGrid->SetFirstAxisColor(Color(200, 50, 50));
    pGrid->SetSecondAxisColor(Color(50, 200, 50));
    new SceneSegment(new GeometryRep(pGrid), scene.GetRootSegment());

    MathSketch* sketchDefault = GeometryFactory::Instance()->CreateMathSketch(nullptr);
    MathSketch* sketchCustom = GeometryFactory::Instance()->CreateMathSketch(nullptr);
    auto sgDefault = new SceneSegment(sketchDefault, scene.GetRootSegment());
    sgDefault->SetRenderLayer(1);
    auto sgCustom = new SceneSegment(sketchCustom, scene.GetRootSegment());
    sgCustom->SetRenderLayer(1);

    ObjectList <MathSketch*> listSketch;
    listSketch << sketchDefault;
    listSketch << sketchCustom;
    return listSketch;
}

//-----------------------------------------------------------------------------
//
// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Sketch example");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    SceneView* pView = new SceneView();
    ExampleWidget example("C3D Vision sketch 2D", pView);

    // Create Scene
    ObjectList<MathSketch*> lstSketch =
        InitScene(*pView->sceneContent(), *pView->viewport());
    // Create editor
    SketchEditor editor(lstSketch);
    editor.LoadTestSketch();

    QObject::connect(pView, &SceneView::hover3D, [&editor, &pView](const MbLine3D& line)
    {
        MbCartPoint3D placePoint;
        double t;
        double trapSize = 4.0 / pView->viewport()->GetScale();
        MbPlacement3D place(editor.GetSketch().front()->GetPlacement());
        place.LineIntersectionPoint(line.GetOrigin(), line.GetDirection(), placePoint, t);
        
        editor.HitTest({ placePoint.x, placePoint.y }, trapSize);
        editor.Highlight();

        pView->update();
    });

    QObject::connect(pView, &SceneView::select3D, [&editor, &pView](const MbLine3D&/*line*/)
    {
        editor.Select();
        pView->update();
    });
    pView->ZoomToFit();

    QtVision::setWindowPosition(example);
    example.show();

    editor.InitMarkers(pView->sceneContent()->GetRootSegment());
    return app.exec();
}
