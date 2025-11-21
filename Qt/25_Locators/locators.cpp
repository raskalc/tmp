#include "locators.h"

#include <QColorDialog>
#include <QResizeEvent>
#include <QComboBox>
#include <QPainter>
#include <QFile>

#include <mesh.h>
#include <cur_contour3d.h>
#include <space_instance.h>
#include <action_surface.h>
#include <templ_array2.h>
#include <mb_cart_point3d.h>
#include <surf_plane.h>
#include <surf_spline_surface.h>

#include <vsn_segmentfeatures.h>
#include <vsn_geometryrep.h>
#include <vsn_pointgeometry.h>
#include <cur_line_segment3d.h>

#include <last.h>

//-----------------------------------------------------------------------------
// Создание математической поверхности
// ---
static MbSurface* createSurface()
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

/* Locators */
Locators::Locators()
    : m_pLocProcess(nullptr)
{
    m_curPoint = QCursor(QPixmap(":/res/point_cur.cur"));
    m_curEdge = QCursor(QPixmap(":/res/edge.cur"));
    m_curFace = QCursor(QPixmap(":/res/face.cur"));
    m_curVertex = QCursor(QPixmap(":/res/vertex.cur"));
    // initialization camera processes 
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//---------------------------------------------------------------------------
//
// ---
Locators::~Locators()
{
}

//---------------------------------------------------------------------------
//
// ---
bool Locators::isValid() const { return true;}

//---------------------------------------------------------------------------
//
// ---
void Locators::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetBackgroundColour(Color(134, 134, 134));
    viewport()->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::Front);

    Essence* pEssence = graphicsEngine()->GetTopEssence();
    Q_ASSERT(pEssence != nullptr);
    m_pLocProcess = new LocatorsProcess(this, pEssence);
    Object::Connect(m_pLocProcess, &LocatorsProcess::valueLocXYChanged, this, &Locators::valueLocXYChanged);
    Object::Connect(m_pLocProcess, &LocatorsProcess::valueConvertXYZChanged, this, &Locators::valueConvertXYZChanged);
    m_pLocProcess->UpdateScene(LocatorsProcess::Model);
}

//---------------------------------------------------------------------------
//
// ---
void Locators::valueLocXYChanged(const PointI& pnt)
{
    emit valueLocXChanged(QString::number(pnt.GetX()));
    emit valueLocYChanged(QString::number(pnt.GetY()));
}

//---------------------------------------------------------------------------
//
// ---
void Locators::valueConvertXYZChanged(const MbCartPoint3D& pnt)
{
    m_pnt.Init(pnt);
    emit valueConvertXChanged(QString::number(m_pnt.x));
    emit valueConvertYChanged(QString::number(m_pnt.y));
    emit valueConvertZChanged(QString::number(m_pnt.z));
    setCursor(bitmapCursor(18));
}

//---------------------------------------------------------------------------
//
// ---
void Locators::slotLocatorChenged(int index)
{
    QComboBox* typeSwitcherBox = qobject_cast<QComboBox*>(sender());
    Q_ASSERT(typeSwitcherBox != nullptr);
    QVariant val = typeSwitcherBox->itemData(index);
    if (val.isValid())
        m_pLocProcess->UpdateScene(static_cast<LocatorsProcess::TypeLoc>(val.toInt()));
}

//---------------------------------------------------------------------------
//
// ---
QPixmap Locators::paintPixmap(int size, QColor c) const
{
    QString strX = "x = "; strX += QString::number(m_pnt.x, 'f', 3);
    QString strY = "y = "; strY += QString::number(m_pnt.y, 'f', 3);
    QString strZ = "z = "; strZ += QString::number(m_pnt.z, 'f', 3);
    QFontMetrics fm(font());
    int height = fm.boundingRect("Q").height();
    QPixmap result(size + fm.boundingRect(strX).width() + height * 2, size * 6);
    result.fill(c);
    QPainter p(&result);
    p.setFont(font());
    p.setPen(QPen(Qt::white, 2));
    p.drawLine(0, 0, size, size);
    p.drawLine(0, size, size, 0);

    p.drawText(size * 2, size * 2, strX);
    p.drawText(size * 2, size * 2 + height, strY);
    p.drawText(size * 2, size * 2 + height * 2, strZ);
    return result;
}

//---------------------------------------------------------------------------
//
// ---
QCursor Locators::bitmapCursor(int size) const
{
    return QCursor(paintPixmap(size, QColor(Qt::transparent)), size / 2, size / 2);
}

//---------------------------------------------------------------------------
//
// ---
void Locators::mouseMoveEvent(QMouseEvent* event)
{
    QtVision::QtOpenGLSceneWidget::mouseMoveEvent(event);
    //    setCursor(Qt::BlankCursor);
}

/* SnapContainer */
SnapContainer::SnapContainer(Object* parent)
    : Object(parent)
{
}

SnapContainer::~SnapContainer()
{
    ClearGeometryRep();
}

// ----------------------------------------------------------------------------
//
// ---
void SnapContainer::AddGeometryRep(GeometryRep* pGeometryRep)
{
    ClearGeometryRep();
    for (size_t i = 0, count = pGeometryRep->GetGeometryCount(); i < count; ++i)
    {
        WireframeGeometry* pGeometry = vobject_cast<WireframeGeometry*>(pGeometryRep->GetGeomAt(i));
        if (GridGeometry* pGridGeometry = vobject_cast<GridGeometry*>(pGeometry))
            m_lstSnapPoints.push_back(new SnapGridRep(pGridGeometry));
        else if (MathGeometry* pMathGeometry = vobject_cast<MathGeometry*>(pGeometry))
            m_lstSnapPoints.push_back(new SnapSurfaceRep(static_cast<const MbSpaceInstance*>(pMathGeometry->GetMathItem())));
    }
}

// ----------------------------------------------------------------------------
//
// ---
void SnapContainer::ClearGeometryRep()
{
    for (auto it :  m_lstSnapPoints)
        delete it;
    m_lstSnapPoints.clear();
}

// ----------------------------------------------------------------------------
//
// ---
MbCartPoint3D SnapContainer::CoordinateCorrection(const MbCartPoint3D& pnt, double eps) const
{
    MbCartPoint3D p(pnt);
    // TODO: custom algorithm for snap priority or something else should be here
    for (auto it : m_lstSnapPoints)
    {
        p = it->CoordinateCorrection(pnt, eps);
        break;
    }
    return p;
}

/* LocatorsProcess */
LocatorsProcess::LocatorsProcess(Locators* pSceneWidget, Node* pParent)
    : Essence(pParent)
    , m_pSceneWidget(pSceneWidget)
    , m_pMouseDevice(new MouseDevice())
    , m_pMouseHandler(new MouseEventHandler())
    , m_pCoordLocator(nullptr)
    , m_pSnapContainer(nullptr)
    , m_pSceneSegment(nullptr)
{
    m_pMouseHandler->SetInteractionDevice(m_pMouseDevice);
    AddFeature(m_pMouseHandler);
    Object::Connect(m_pMouseHandler, &MouseEventHandler::MouseMove, this, &LocatorsProcess::slotMouseMove);

    m_pSnapContainer = new SnapContainer(this);
    SceneSegment* rootSegment = m_pSceneWidget->sceneContent()->GetRootSegment();
    VSN_ASSERT(rootSegment != nullptr);
    CursorGeometry* pCursorGeometry = new CursorGeometry(4.0);
    m_pCursorSegment = new SceneSegment(new GeometryRep(pCursorGeometry), rootSegment);
    m_pCursorSegment->AddFeature(new Features::NoScalable);
    m_pCursorSegment->SetRenderLayer(1, false);
}

//-----------------------------------------------------------------------------
//
// ---
LocatorsProcess::~LocatorsProcess()
{
}

//-----------------------------------------------------------------------------
//
// ---
void LocatorsProcess::UpdateScene(LocatorsProcess::TypeLoc type)
{
    SceneSegment* rootSegment = m_pSceneWidget->sceneContent()->GetRootSegment();
    VSN_ASSERT(rootSegment != nullptr);
    // clear snap container
    m_pSnapContainer->ClearGeometryRep();

    bool bInitParams = false;
    AbsCoordLocator* newLocator = nullptr;
    GeometryRep* newGeometryRep = nullptr;
    switch (type)
    {
        case Model:
            newLocator = new ModelCoordLocator(this);
            break;
        case Plane: // create a grid on the XY plane.
        {
            GridGeometry* geomtry = new GridGeometry(GridGeometry::XYPlane, *m_pSceneWidget->viewport());
            newGeometryRep = new GeometryRep(geomtry);
            SurfaceScreenCoordLocator* pLocator = new SurfaceScreenCoordLocator(SPtr<const MbSurface>(&geomtry->GetPlane()), this);
            newLocator = pLocator;
        }
        break;
        case Surface: // create a surface.
        {
            SPtr<MbSurface> pSurface(createSurface());
            newGeometryRep = GeometryFactory::Instance()->CreateMathRep(new MbSpaceInstance(*pSurface), CommandType::Synchronous);
            SurfaceScreenCoordLocator* pLocator = new SurfaceScreenCoordLocator(pSurface, true, this);
            newLocator = pLocator;
            bInitParams = true;
        }
        break;
        default:
            break;
    }

    VSN_DELETE_AND_NULL(m_pCoordLocator);
    if (newLocator)
        m_pCoordLocator = newLocator;

    VSN_DELETE_AND_NULL(m_pSceneSegment);
    // add grid to scene
    if (newGeometryRep)
    {
        m_pSnapContainer->AddGeometryRep(newGeometryRep);
        m_pSceneSegment = new SceneSegment(newGeometryRep, rootSegment);
        m_pSceneSegment->AddFeature(new Features::DoubleSidedLighting());

        if (bInitParams)
        {
            std::set<Material*> set = m_pSceneSegment->GetMaterials(); Q_ASSERT(set.size() == 1);
            (*set.begin())->SetDiffuse(Color(0, 100, 0));
        }
    }
    m_pSceneWidget->viewport()->ZoomToFit(m_pSceneWidget->sceneContent()->GetBoundingBox());
    m_pSceneWidget->update();
}

//-----------------------------------------------------------------------------
//
// ---
void LocatorsProcess::slotMouseMove(MouseEventObject* pMouse)
{
    emit valueLocXYChanged(pMouse->GetPoint());
    Point3DF pnt;
    if (m_pCoordLocator == nullptr)
    {
        emit valueConvertXYZChanged(pnt);
        return;
    }
    if (m_pCoordLocator->Convert(pMouse->GetPoint(), pnt, *m_pSceneWidget->viewport()))
    {
        pnt = m_pSnapContainer->CoordinateCorrection(pnt);
        emit valueConvertXYZChanged(pnt);
        MbMatrix3D m;
        m.SetOrigin() = pnt;
        m_pCursorSegment->GetTransform().SetMatrix(m);
        m_pSceneWidget->update();
    }
    m_oldpnt = pnt;
}
