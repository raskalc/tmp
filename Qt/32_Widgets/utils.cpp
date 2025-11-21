#include "utils.h"

#include <vsn_coordlocator.h>
#include <vsn_prchangewidget.h>
#include <vsn_widgetmodels.h>
#include <surf_plane.h>
#include <vsn_painter.h>
#include <vsn_brush.h>
#include <vsn_image.h>
#include <vsn_planemarker.h>
#include <vsn_image.h>
#include <mb_axis3d.h>
#include <cur_line3d.h>
#include <qt_resstream.h>

#include <last.h>

namespace VSN {

namespace
{
    const Vector3DF IsoHorizontal = Vector3DF(1,0,0);
    const Vector3DF IsoVertical = Vector3DF(0,1,0);
    const Vector3DF IsoDepth = IsoHorizontal|IsoVertical;

    /// xyz
    const struct { Vector3DF x = IsoHorizontal;  Vector3DF y = IsoVertical; } g_front;
    const struct { Vector3DF x = -IsoHorizontal; Vector3DF y = IsoVertical; } g_rear;
    const struct { Vector3DF x = IsoHorizontal;  Vector3DF y = IsoDepth; }    g_bottom;
    const struct { Vector3DF x = IsoHorizontal;  Vector3DF y = -IsoDepth; }   g_top;
    const struct { Vector3DF x = IsoDepth;     Vector3DF y = IsoVertical; } g_left;
    const struct { Vector3DF x = -IsoDepth;    Vector3DF y = IsoVertical; } g_right;

    template<class Placement>
    static inline Point3DF makeOrigin( const Placement & place, double offset )
    { return Point3DF() + (place.x | place.y * offset); }
}

//---------------------------------------------------------------------------
//
// ---
Widget3DModelPtr createBoxModel()
{
    Widget3DModelPtr model(new Widget3DModel());
    float s = 30.0f;
    float r = Vector3DF(s, s, 0).Length();
    Color white = Color(240, 240, 240);

    RectF rect; rect.InitCoords(-s, -s, s, s);
    //top
    {
        Painter p(model->AddRect(DefaultItems::wTop, white, Placement3DF(g_top.x, g_top.y, makeOrigin(g_top,s)), rect));
        QtVision::QtResStream stream(":/res/t.png");
        Image img(stream);
        p.DrawImage({ -s,-s }, img);
    }
    // bottom
    {
        Painter p(model->AddRect(DefaultItems::wBottom, white, Placement3DF(g_bottom.x, g_bottom.y, makeOrigin(g_bottom, s)), rect));
        QtVision::QtResStream stream(":/res/bo.png");
        Image img(stream);
        p.DrawImage({ -s,-s }, img);
    }
    // Rear
    {
        Painter p(model->AddRect(DefaultItems::wRear, white, Placement3DF(g_rear.x, g_rear.y, makeOrigin(g_rear, s)), rect));
        QtVision::QtResStream stream(":/res/b.png");
        Image img(stream);
        p.DrawImage({ -s,-s }, img);
    }
    // front
    {
        Painter p(model->AddRect(DefaultItems::wFront, white, Placement3DF(g_front.x, g_front.y, makeOrigin(g_front, s)), rect));
        QtVision::QtResStream stream(":/res/f.png");
        Image img(stream);
        p.DrawImage({ -s,-s }, img);
    }
    // left
    {
        Painter p(model->AddRect(DefaultItems::wLeft, white, Placement3DF(g_left.x, g_left.y, makeOrigin(g_left, s)), rect));
        QtVision::QtResStream stream(":/res/l.png");
        Image img(stream);
        p.DrawImage({ -s,-s }, img);
    }
    // right
    {
        Painter p(model->AddRect(DefaultItems::wRight, white, Placement3DF(g_right.x, g_right.y, makeOrigin(g_right, s)), rect));
        QtVision::QtResStream stream(":/res/r.png");
        Image img(stream);
        p.DrawImage({ -s,-s }, img);
    }
    // disk
    {
        MbVector3D dir = IsoVertical;
        MbCartPoint3D origin = MbCartPoint3D() - IsoVertical * (double)s;

        Painter p(model->AddDisk(-1, Color(255, 255, 255), Placement3DF(origin, dir), r * 1.35, r * 1.1));
        QtVision::QtResStream stream(":/res/c.png");
        Image img(stream);
        p.DrawImage({ -60,-60 }, img);
    }
    model->SetHighlightColor(Color(0.5f, 0.7f, 0.9f, 0.3f));
    return model;
}

//---------------------------------------------------------------------------
//
// ---
Widget3DModelPtr createBaseModel()
{
    Widget3DModelPtr model(new Widget3DModel());

    float l = 40.0f;
    float ln = l * 1.4f;
    Point3DF pnt = Point3DF(ln + 5, 0, 0);
    model->AddMarker(-1, pnt, MarkerID::labelX);
    pnt = Point3DF(0, ln + 5, 0);
    model->AddMarker(-1, pnt, MarkerID::labelY);
    pnt = Point3DF(0, 0, ln + 5);
    model->AddMarker(-1, pnt, MarkerID::labelZ);

    pnt = Point3DF();    
    // add Sphere to 1 state
    model->AddSphere(DefaultItems::Origin, pnt, 5, Color(125, 125, 0), 1);
    // add axis x
    Point3DF pnt2 = Point3DF(l, 0, 0);
    Point3DF pnt3 = Point3DF(ln, 0, 0);
    model->AddCylinder(DefaultItems::wRight, pnt,  pnt2, 2.5f, Color(200, 0, 0), 2);
    model->AddCone    (DefaultItems::wRight, pnt2, pnt3, 5.f,   Color(200, 0, 0), 2);
    // add axis y
    pnt2 = Point3DF(0, l, 0);
    pnt3 = Point3DF(0, ln, 0);
    model->AddCylinder(DefaultItems::wTop, pnt,  pnt2, 2.5f, Color(0, 200, 0), 3);
    model->AddCone    (DefaultItems::wTop, pnt2, pnt3, 5.f,   Color(0, 200, 0), 3);
    // add axis z
    pnt2 = Point3DF(0, 0, l);
    pnt3 = Point3DF(0, 0, ln);
    model->AddCylinder(DefaultItems::wFront, pnt,  pnt2, 2.5f, Color(0, 0, 200), 4);
    model->AddCone    (DefaultItems::wFront, pnt2, pnt3, 5.f,   Color(0, 0, 200), 4);

    model->InsertState(2, 0);
    model->InsertState(3, 0);
    model->InsertState(4, 0);

    return model;
}

//---------------------------------------------------------------------------
//
// ---
Widget3DModelPtr createRotateModel()
{
    Widget3DModelPtr model(new Widget3DModel());
    float l = 40.0f;
    float fRadius = 1.5f;
    Point3DF pnt1; Point3DF pnt2( l, 0.f, 0.f );
    model->AddTorus(1,pnt1, pnt2, fRadius, Color(200, 0, 0), 0, (float)M_PI);
    pnt2 = Point3DF( 0.f, -l,  0.f);
    model->AddTorus(2, pnt1, pnt2, fRadius, Color(0, 200, 0), 0, (float)M_PI);
    pnt2 = Point3DF(0.f, 0.f, l);
    model->AddTorus(3, pnt1, pnt2, fRadius, Color(0, 0, 200));
    return model;
}

//---------------------------------------------------------------------------
//
// ---
Widget3DModelPtr createDirectModel()
{
    Widget3DModelPtr model(new Widget3DModel());
    float l = 40.0f;
    float ln = l * 1.4f;
    Point3DF pnt1;  Point3DF pnt2(0, 0, l); Point3DF pnt3(0, 0, ln);
    model->AddCylinder(0, pnt1, pnt2, 2.8f, Color(20, 140, 200));
    model->AddCone(0, pnt2, pnt3, 6, Color(20, 140, 200));
    pnt1 = Point3DF( -5, -5 ,-5 );  pnt2 = Point3DF(5, 5, 5);
    model->AddCube(0, pnt1, pnt2, Color(220, 220, 220));
    return model;
}

//---------------------------------------------------------------------------
//
// ---
Widget3DModelPtr createSphereModel()
{
    Widget3DModelPtr model(new Widget3DModel());
    Point3DF pnt;
    model->AddSphere(0, pnt, 5, Color(255, 0, 0));
    return model;
}

//---------------------------------------------------------------------------
//
// ---
std::shared_ptr<WidgetCanvasModel> createRectModel()
{
    std::shared_ptr<WidgetCanvasModel> model(new WidgetCanvasModel());
    Painter p(model->GetCanvas());
    p.SetFillBrush(SolidBrush(Color(10,141,211)));
    p.DrawFillRect({ -4,-4 }, { 4,4 });
    return model;
}

//---------------------------------------------------------------------------
//
// ---
std::shared_ptr<WidgetCanvasModel> createPositionModel()
{
    std::shared_ptr<WidgetCanvasModel> model(new WidgetCanvasModel());

    Painter p(model->GetCanvas());

    float r = 6.0;
    p.SetFillBrush(SolidBrush(Color(10, 141, 211)));
    p.DrawFillCircle({ 0.0f, r * 2.0f }, r);
    p.DrawTrianglesPath({ { 0.0f, 0.0f },{ r * 0.7f, r * 1.2f },{ -r * 0.7f, r * 1.2f } });
    return model;
}

//---------------------------------------------------------------------------
//
// ---
WidgetProcessPtr createSpaceMoveProcess()
{
    std::shared_ptr<MoveWidgetProcess> process(new MoveWidgetProcess(nullptr));
    process->SetLocator(new ModelCoordLocator(process.get()));
    return process;
}

//---------------------------------------------------------------------------
//
// ---
WidgetProcessPtr createTouchProcess(WidgetProcessPtr otherProcess, Node* owner )
{
    std::shared_ptr<TouchWidgetProcess> process(new TouchWidgetProcess(owner));
    process->SetWorkProcess(otherProcess.get());
    return process;
}

//---------------------------------------------------------------------------
//
// ---
WidgetProcessPtr createCurveMoveProcess(SPtr<const MbCurve3D> curve, bool local)
{
    std::shared_ptr<MoveWidgetProcess> process(new MoveWidgetProcess(nullptr));
    process->SetLocator(new CurveScreenCoordLocator(curve, process.get()));
    process->SetConvertPlacement(local ? WidgetConvertPlacements::Widget : WidgetConvertPlacements::Scene);
    return process;
}

//---------------------------------------------------------------------------
//
// ---
WidgetProcessPtr createRotateProcess(const MbAxis3D& axis)
{
    std::shared_ptr<RotateWidgetProcess> process(new RotateWidgetProcess(axis));
    process->SetStep(Math::PI2 / 72.0);
    return process;
}

//---------------------------------------------------------------------------
//
// ---
WidgetProcessPtr createSurfaceMoveProcess(SPtr<const MbSurface> surface, bool local)
{
    std::shared_ptr<MoveWidgetProcess> process(new MoveWidgetProcess(nullptr));
    process->SetLocator(new SurfaceScreenCoordLocator(surface, process.get()));
    process->SetConvertPlacement(local ? WidgetConvertPlacements::Widget : WidgetConvertPlacements::Scene);
    return process;
}

const Widget3DModelPtr DefaultModles::GetBoxModel()
{
    static Widget3DModelPtr boxModel = createBoxModel();
    return boxModel;
}

} // namespace VSN

using namespace VSN;
//const Widget3DModelPtr                 DefaultModles::boxModel;      = createBoxModel();
const Widget3DModelPtr                   DefaultModles::baseModel     = createBaseModel();
const Widget3DModelPtr                   DefaultModles::rotateModel   = createRotateModel();
const Widget3DModelPtr                   DefaultModles::directModel   = createDirectModel();
const Widget3DModelPtr                   DefaultModles::pointModel    = createSphereModel();
const std::shared_ptr<WidgetCanvasModel> DefaultModles::rectModel     = createRectModel();
const std::shared_ptr<WidgetCanvasModel> DefaultModles::positionModel = createPositionModel();

const WidgetProcessPtr DefaultProcesses::spaceMove  = createSpaceMoveProcess();
const WidgetProcessPtr DefaultProcesses::xlocalMove = createCurveMoveProcess(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 1,0,0 })));
const WidgetProcessPtr DefaultProcesses::ylocalMove = createCurveMoveProcess(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 0,1,0 })));
const WidgetProcessPtr DefaultProcesses::zlocalMove = createCurveMoveProcess(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 0,0,1 })));

const WidgetProcessPtr DefaultProcesses::xylocalMove = createSurfaceMoveProcess(SPtr<MbSurface>(new MbPlane()));

const WidgetProcessPtr DefaultProcesses::xRotate = createRotateProcess(MbAxis3D::xAxis);
const WidgetProcessPtr DefaultProcesses::yRotate = createRotateProcess(MbAxis3D::yAxis);
const WidgetProcessPtr DefaultProcesses::zRotate = createRotateProcess(MbAxis3D::zAxis);
