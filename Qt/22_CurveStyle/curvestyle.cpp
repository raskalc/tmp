#include <mb_vector3d.h>
#include <mb_cart_point3d.h>
#include <mb_nurbs_function.h>
#include <mb_point_mating.h>
#include <cur_nurbs3d.h>
#include <mesh.h>
#include <space_instance.h>

#include <vsn_pen.h>
#include <vsn_mathgeometry.h>
#include <qt_openglwidget.h>
#include <last.h>

using namespace VSN;

///////////////////////////////////////////////////////////////////////////////
//
// Создание сцены из математических объектов
//
///////////////////////////////////////////////////////////////////////////////
class CurveStyle : public QtVision::QtOpenGLSceneWidget
{
public:
    explicit CurveStyle(QWidget* parent = nullptr);
private:
    void createScene();
    virtual void initializeGL();
public:
    SPtr<MbSurface> m_ptrSurface;
//    std::vector<SPtr<MbCurve3D>> m_catcher;
};

//-----------------------------------------------------------------------------
// 
// ---
CurveStyle::CurveStyle(QWidget* pParent)
    : QtVision::QtOpenGLSceneWidget(pParent)
    , m_ptrSurface(nullptr)
{
    createScene();
    QtVision::createProcessesCameraControls(graphicsEngine(), { QtVision::pt_Pan | QtVision::pt_Zoom });
}

//-----------------------------------------------------------------------------
// 
// ---
void CurveStyle::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    mainLight()->SetDoubleSided(true);
    graphicsView()->GetOrientationMarker()->SetVisible(false);
    viewport()->SetBackgroundColour(Color(90, 90, 90));
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 400.0));
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
}

//------------------------------------------------------------------------------
// Добавить отрезок с заданным пером и смещением
// ---
static void AddLineSegment(SceneSegment* root, const Pen& pen, const MbVector3D& move)
{
    GeomLineSegmentObject* geom = new GeomLineSegmentObject;
    MbCartPoint3D p1(100.0, 0.0, 0.0);
    MbCartPoint3D p2(200.0, 0.0, 0.0);
    p1.Move(move);
    p2.Move(move);
    geom->InitSegment(p1, p2);
    geom->SetPen(pen);
    SceneSegment* pGeometry = new SceneSegment(new GeometryRep(geom), root);
    VSN_UNUSED(pGeometry);
}

//------------------------------------------------------------------------------
// Добавить nurbs с заданным пером
// ---
static void AddNurbsSegment(SceneSegment* pTopSegment, const Pen& pen)
{
    SArray<MbCartPoint3D> points;
    points.Add({ 80.0, -43.0, 35.0 }); points.Add({ 42.0, -48.0, 86.0 });
    points.Add({ 36.0, -27.0, 36.0 }); points.Add({ 18.0, -49.0, 25.0 });

    MbeSplineParamType npType = spt_ChordLength;
    MbeSplineCreateType useInitThrough = sct_Version2;
    RPArray<MbPntMatingData<MbVector3D>> allData;
    for (size_t i = 0, c = points.Count(); i < c; ++i)
        allData.Add(nullptr);

    MbCurve3D* nurbs = MbNurbs3D::CreateNURBS4(points, npType, false, allData, useInitThrough);
    MbSpaceInstance* pInstance = new MbSpaceInstance(*nurbs);
    ::AddRefItem(pInstance);
    pInstance->Move({ 90, 0, -50 });

    MbMesh* pMesh = new MbMesh();
    ::AddRefItem(pMesh);
    pInstance->CalculateMesh(MbStepData(), MbFormNote(), *pMesh);
    std::vector<const MbPolygon3D*> polygons;
    pMesh->GetPolygons(polygons);

    GeomPolylineObject* pGeometry = new GeomPolylineObject(); pGeometry->SetPen(pen);
    for (const auto& cur : polygons)
    {
        std::vector<MbCartPoint3D> pointsPolygon;
        const MbFloatPolygon3D* polygon = dynamic_cast<const MbFloatPolygon3D*>(cur);
        polygon->GetPoints(pointsPolygon);
        pGeometry->AddPolyline(pointsPolygon);
    }
    new SceneSegment(new GeometryRep(pGeometry), pTopSegment);

    ::ReleaseItem(pMesh);
    ::ReleaseItem(pInstance);
}

//-----------------------------------------------------------------------------
// 
// ---
void CurveStyle::createScene()
{
    SceneSegment* rootSegment = sceneContent()->GetRootSegment();
    // 1 solid green linesegment
    AddLineSegment(rootSegment, Pen(Color(0, 120, 0)), MbVector3D());
    // 2 different dashes lines with colors
    Pen pen1(1, PenStyle::axial, Color(120, 30, 0));
    AddLineSegment(rootSegment, pen1, MbVector3D(0, 10, 0));
    // 3
    AddLineSegment(rootSegment, Pen(1, PenStyle::dashed, Color(255, 255, 255)), MbVector3D(0, 20, 0));
    // 4
    Pen pen3(1, PenStyle::divide, Color(250, 233, 16));
    AddLineSegment(rootSegment, pen3, MbVector3D(0, 30, 0));
    // 5
    Pen pen4(PenStyle::axialFat);
    pen4.SetColor(Color(255, 255, 255));
    AddLineSegment(rootSegment, pen4, MbVector3D(0, 40, 0));
    // 6 style, color and width
    Pen pen6(5, PenStyle::dashedFat, Color(153, 122, 141));
    AddLineSegment(rootSegment, pen6, MbVector3D(0, 50, 0));
    // 7
    Pen pen7(2, PenStyle::axial, Color(255, 30, 0));
    AddNurbsSegment(rootSegment, pen7);
}

/**/
int main(int argc, char** argv)
{
 #if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
     _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
 #endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("CurveStyle");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    CurveStyle widget;
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}

