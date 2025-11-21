#include "specialhotpointwidget.h"
#include <QColorDialog>
#include <cur_nurbs3d.h>
#include <mesh.h>
#include <space_instance.h>
#include <action_surface.h>
#include <surf_spline_surface.h>
#include <qt_colorbutton.h>
#include <last.h>

//-----------------------------------------------------------------------------
// Создание математической поверхности
// ---
MbSurface* SpecialHotPointWidget::CreateSurface()
{
    MbSurface* res = nullptr;
    size_t cols = 10;
    size_t rows = 7;
    MbCartPoint3D p1(-83.575870079265712, -25.923766444455310, 109.49963652372101);
    MbCartPoint3D p2(-62.808212592316238, 88.572868685222247, -25.764656092906037);
    MbCartPoint3D p3(58.207692458151655, 73.666702979660442, -131.87439543781210);
    MbCartPoint3D p4(131.21646810517802, -65.241478885212501, -65.974989219965508);
    SplineSurface(p1, p2, p3, p4, cols, rows, 4, 4, res);

    MbSplineSurface* surf = dynamic_cast<MbSplineSurface*>(res);
    Array2<MbCartPoint3D> points((uint16)rows, (uint16)cols);
    auto el = points.SetLine(0);
    (*el++) = MbCartPoint3D(-83.575870079265712, -25.923766444455310, 109.49963652372101);
    (*el++) = MbCartPoint3D(-81.268352580715771, -13.201918096713360, 94.470270677429113);
    (*el++) = MbCartPoint3D(-78.960835082165829, -0.48006974897140964, 79.440904831137217);
    (*el++) = MbCartPoint3D(-76.808916559942418, 12.219517175038760, 64.450139214723279);
    (*el++) = MbCartPoint3D(-75.882773508657749, 25.108638176652960, 50.116212811653213);
    (*el++) = MbCartPoint3D(-76.536025801833091, 39.666124325163828, 36.914890015635997);
    (*el++) = MbCartPoint3D(-77.875052336451134, 57.272782007209202, 24.553544585811451);
    (*el++) = MbCartPoint3D(-78.342748708959874, 74.965009571764170, 11.631047625546390);
    (*el++) = MbCartPoint3D(-77.051679684583206, 90.199892894235987, -2.8023116801522172);
    (*el++) = MbCartPoint3D(-73.973744745362396, 102.37825303404300, -18.600828945136765);

    el = points.SetLine(1);
    (*el++) = MbCartPoint3D(-47.777147048525094, -32.476718517914840, 80.253865566439927);
    (*el++) = MbCartPoint3D(-47.206259479299199, -19.302851389228856, 66.509000532512303);
    (*el++) = MbCartPoint3D(-47.283776383342222, -5.8838734882200132, 52.991157355445509);
    (*el++) = MbCartPoint3D(-49.856884738041700, 11.279079059042097, 41.275655996728261);
    (*el++) = MbCartPoint3D(-55.144867198756167, 34.559170630270692, 32.471713559464710);
    (*el++) = MbCartPoint3D(-60.250613480755717, 59.094304046309794, 23.670449315904669);
    (*el++) = MbCartPoint3D(-62.730393333913987, 79.210821622542653, 11.805341653917589);
    (*el++) = MbCartPoint3D(-62.563070397881916, 93.531667012348734, -2.7968555275754747);
    (*el++) = MbCartPoint3D(-60.359992981327949, 103.44908855118707, -18.661792394234109);
    (*el++) = MbCartPoint3D(-56.688214235156622, 110.66278924359935, -34.896449625009112);

    el = points.SetLine(2);
    (*el++) = MbCartPoint3D(-12.004447279929131, -38.942892344650559, 50.947339624579691);
    (*el++) = MbCartPoint3D(-13.665069155269384, -23.015155900556987, 38.462475043580469);
    (*el++) = MbCartPoint3D(-19.719377971258261, 2.0583263412995363, 30.704588570027891);
    (*el++) = MbCartPoint3D(-31.005204079398016, 35.714278517991460, 28.424402103303937);
    (*el++) = MbCartPoint3D(-39.744741659677295, 66.304486854106855, 22.603297018325943);
    (*el++) = MbCartPoint3D(-43.643253252454166, 86.574775763591759, 9.9973381023152541);
    (*el++) = MbCartPoint3D(-44.401514703506834, 98.477252481468895, -5.7555044843215057);
    (*el++) = MbCartPoint3D(-42.992238122732616, 105.55773859988783, -22.033960588220207);
    (*el++) = MbCartPoint3D(-40.113765636368271, 110.16973863845652, -37.951072521756764);
    (*el++) = MbCartPoint3D(-36.413351305289922, 113.69449135067286, -53.411516569529127);

    el = points.SetLine(3);
    (*el++) = MbCartPoint3D(23.729736988160131, -43.983518393368939, 21.147949262628352);
    (*el++) = MbCartPoint3D(18.544421547103905, -21.189812711775900, 11.432066588198985);
    (*el++) = MbCartPoint3D(4.5126407865311933, 15.301995291893370, 11.518866572450978);
    (*el++) = MbCartPoint3D(-9.5417382537257325, 54.904000595253308, 12.997647233113636);
    (*el++) = MbCartPoint3D(-17.237446905743631, 80.146479034151653, 3.3056354121122737);
    (*el++) = MbCartPoint3D(-19.946191192952156, 93.609645058674431, -12.071497601782115);
    (*el++) = MbCartPoint3D(-19.956898798071901, 100.50055705144389, -28.520506038579086);
    (*el++) = MbCartPoint3D(-18.645549378317103, 104.08140588792426, -44.496826141326217);
    (*el++) = MbCartPoint3D(-16.768525417898399, 106.29446519528254, -59.635802878010715);
    (*el++) = MbCartPoint3D(-14.650681555484407, 108.49544069987564, -73.912386084508654);

    el = points.SetLine(4);
    (*el++) = MbCartPoint3D(57.817145117676226, -52.640369983850498, -8.6163824535636930);
    (*el++) = MbCartPoint3D(46.902871428455484, -38.199104996250099, -21.610325510754958);
    (*el++) = MbCartPoint3D(29.206384901244167, -17.355031939926583, -31.432063769717956);
    (*el++) = MbCartPoint3D(12.119942894247787, 14.183532921396353, -33.159806918083220);
    (*el++) = MbCartPoint3D(4.2949656348553100, 43.980203835985520, -36.745408699495016);
    (*el++) = MbCartPoint3D(0.99548284940490372, 61.986824298584494, -47.392789681108091);
    (*el++) = MbCartPoint3D(-0.19216061408275967, 72.044020248195054, -60.985294283644549);
    (*el++) = MbCartPoint3D(0.10284817285197313, 78.829738542148135, -74.447721804249213);
    (*el++) = MbCartPoint3D(1.4191407496653086, 84.953283571552319, -86.728691388721529);
    (*el++) = MbCartPoint3D(3.2351192238722386, 91.717201382954215, -97.758601130857556);

    el = points.SetLine(5);
    (*el++) = MbCartPoint3D(93.753932492836668, -60.091831543125515, -37.445940526664565);
    (*el++) = MbCartPoint3D(81.201649222757922, -50.032263327468058, -48.792654340733392);
    (*el++) = MbCartPoint3D(64.803164724064601, -41.567259045331042, -62.110381869395468);
    (*el++) = MbCartPoint3D(46.706420757009361, -31.092949450526852, -75.716891861838718);
    (*el++) = MbCartPoint3D(29.774377135588324, -16.963283764533276, -87.249639804993748);
    (*el++) = MbCartPoint3D(18.435622785892257, 0.55480728080077313, -96.002035563966317);
    (*el++) = MbCartPoint3D(13.979285632490765, 19.229922236055071, -103.16633241894023);
    (*el++) = MbCartPoint3D(14.239157366805799, 37.301346045741369, -109.64522417858271);
    (*el++) = MbCartPoint3D(16.648445023388987, 54.395835304080101, -115.68257927571818);
    (*el++) = MbCartPoint3D(19.438771440156643, 70.856532034408787, -121.42364222060873);

    el = points.SetLine(6);
    (*el++) = MbCartPoint3D(131.21646042951048, -65.241485106830154, -65.974992281919810);
    (*el++) = MbCartPoint3D(121.46651912248264, -51.215240514854585, -74.028458790683899);
    (*el++) = MbCartPoint3D(107.84489231988736, -40.433857473459874, -83.729745532594691);
    (*el++) = MbCartPoint3D(91.493199735489156, -31.904424487218012, -94.557960033862841);
    (*el++) = MbCartPoint3D(74.618519417975151, -23.660306660516202, -105.63304432868195);
    (*el++) = MbCartPoint3D(59.808191074434497, -13.056128627675223, -115.92029007911053);
    (*el++) = MbCartPoint3D(49.033547999069242, 1.2617670509024550, -124.43477797973567);
    (*el++) = MbCartPoint3D(42.872575488811286, 18.884428762731876, -130.89782200038130);
    (*el++) = MbCartPoint3D(40.649315289703679, 38.856144651954580, -135.68298906387125);
    (*el++) = MbCartPoint3D(40.712933589203089, 60.123471285035592, -139.52540906185638);

    Array2<double> weights((uint16)rows, (uint16)cols);
    for (size_t i = 0; i < rows; ++i)
    {
        double* pWeight = weights.SetLine(i);
        for (size_t j = 0; j < cols; ++j)
            (*pWeight++) = 1.;
    }
    surf->Init(points, weights);
    return res;
}

/* SpecialWidgets */
SpecialHotPointWidget::SpecialHotPointWidget()
    : m_pCurentSegment(nullptr)
{
    m_pWidget = new HotPointWidget(graphicsScene());
    m_pWidget->SetSize(10);
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
//
// ---
SpecialHotPointWidget::~SpecialHotPointWidget()
{
    VSN_DELETE_AND_NULL(m_pWidget);
    VSN_DELETE_AND_NULL(m_pCurentSegment);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::Front);
    Object::Connect(m_pWidget, &SceneWidget::OnModified, this, &SpecialHotPointWidget::SlotModify);
    SlotModify(m_pWidget);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::SlotModify(SceneWidget* item)
{
    Point3DF pnt = item->GetOrigin();
    emit valueConvertXYZChanged(pnt);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::UpdateType(int Index)
{
    m_pWidget->SetStyle((HotPointWidget::Style)(Index));
    update();
}
//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::UpdateScene(int Index)
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    VSN_ASSERT(pTopSegment != nullptr);
    VSN_DELETE_AND_NULL(m_pCurentSegment);
    AbsCoordLocator* newLocator = nullptr;
    bool bLocal = false;

    switch (Index)
    {
    case 0:
        newLocator = new ModelCoordLocator(this);
        bLocal = true;
        break;
    case 1:
    {
        SArray<MbCartPoint3D> points;
        points.Add({ 80, -43, 35 });
        points.Add({ 42, -48, 86 });
        points.Add({ 36, -27, 36 });
        points.Add({ 18, -49, 25 });
        MbCube cube;
        for (int i=0; i < 4; i++)
        {
            MbCartPoint3D pnt = points[i];
            cube.Include(pnt.x, pnt.y, pnt.z);
        }

        SPtr<MbNurbs3D> sourceCurve; 
        sourceCurve = MbNurbs3D::Create(3, points, false, nullptr);
        MathRepresentation* pNurbs = new MathRepresentation();
        pNurbs->SetBuildType(CommandType::Synchronous);
        SPtr<MbSpaceInstance> inst(new MbSpaceInstance(*sourceCurve));
        SPtr<MbMesh> pMesh(new MbMesh());
        inst->CalculateMesh(MbStepData(ist_SpaceStep, 0.02), MbFormNote(), *pMesh);
        pNurbs->SetMathItem(pMesh);
        m_pCurentSegment = new SceneSegment(pNurbs, pTopSegment);
        m_pWidget->Init(points[0]);
        newLocator = new CurveScreenCoordLocator(sourceCurve); 
        viewport()->ZoomToFit(cube);
    }
    break;
    case 2:
    {
        SPtr<MbSurface> pSurface(CreateSurface());
        GeometryRep* newGeometryRep = GeometryFactory::Instance()->CreateMathRep(new MbSpaceInstance(*pSurface), CommandType::Synchronous);
        m_pCurentSegment = new SceneSegment(newGeometryRep, pTopSegment);
        std::set<Material*> set = m_pCurentSegment->GetMaterials(); Q_ASSERT(set.size() == 1);
        (*set.begin())->SetDiffuse(Color(0, 100, 0));
        m_pCurentSegment->AddFeature(new Features::DoubleSidedLighting());
        MbCartPoint3D pntCenter;
        pSurface->GetCentre(pntCenter);
        m_pWidget->Init(pntCenter);
        newLocator = new SurfaceScreenCoordLocator(pSurface, true, this);
        ZoomToFit();
    }
    break;
    default:
        break;
    }
    m_pWidget->SetLocator(newLocator,bLocal);
    updateWidget();
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::ChangeColor(const QColor& color)
{
    m_pWidget->SetPrimaryColor(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::ChangeHightLight(const QColor& color)
{
    m_pWidget->SetHighlightColor(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::ChangedSize(int nValue)
{
    m_pWidget->SetSize(nValue);
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::SetChecked(bool checked)
{
    m_pWidget->SetHighlightEnable(checked);
}

//---------------------------------------------------------------------------
//
// ---
void SpecialHotPointWidget::valueConvertXYZChanged(const Point3DF& pnt)
{
    emit valueConvertXChanged(QString::number(pnt.x));
    emit valueConvertYChanged(QString::number(pnt.y));
    emit valueConvertZChanged(QString::number(pnt.z));
}
