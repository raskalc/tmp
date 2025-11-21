#include <QApplication>
#include <QEvent>
#include <QMouseEvent>
#include <qt_openglwidget.h>
#include <cur_line_segment.h>
#include <vsn_geomsamples.h>
#include <vsn_color.h>
#include <last.h>

using namespace VSN;

/* LineSegment */
class LineSegment : public QtVision::QtOpenGLSceneWidget
{
public:
    explicit LineSegment(QWidget* pParent = nullptr);
    virtual ~LineSegment();
protected:
    virtual void initializeGL();
private:
    GeomLineSegmentObject* addLineSegment(const MbCartPoint3D& cp1, const MbCartPoint3D& cp2);
    MbCartPoint3D getWord(const QPoint& p);
protected:
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void mouseMoveEvent(QMouseEvent *event);
private:
    std::unique_ptr<MbCartPoint3D> m_ptrPnt1;
    SceneSegment* m_pPhantomSegmentLine;
    GeomLineSegmentObject* m_pPhantomGeom;
};

//-----------------------------------------------------------------------------
// 
// ---
LineSegment::LineSegment(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_pPhantomGeom(nullptr)
{
}

//-----------------------------------------------------------------------------
// 
// ---
LineSegment::~LineSegment()
{
}

//-----------------------------------------------------------------------------
// 
// ---
void LineSegment::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    GlobalFlags::SetPixelCullingEnabled(false);
    graphicsView()->GetOrientationMarker()->SetVisible(false);
    viewport()->SetBackgroundColour(Color(0xf0, 0xf8, 0xff));
    GeomLineSegmentObject* geom = addLineSegment(MbCartPoint3D(80, 50, 0), MbCartPoint3D(500, 200, 0));
    geom->SetLineWidth(4.0);
    geom->SetWireframeColor(Color(70, 30, 70));
    viewport()->ZoomToFit(graphicsScene()->GetGlobalBoundingBox());
}

//-----------------------------------------------------------------------------
// 
// ---
GeomLineSegmentObject* LineSegment::addLineSegment(const MbCartPoint3D& cp1, const MbCartPoint3D& cp2)
{
    SceneSegment* rootSegment = sceneContent()->GetRootSegment();
    GeomLineSegmentObject* geom = new GeomLineSegmentObject;
    SceneSegment* pSegmentLine = new SceneSegment(new GeometryRep(geom), rootSegment);
    VSN_UNUSED(pSegmentLine);
    geom->InitSegment(cp1, cp2);
    return geom;
}

//-----------------------------------------------------------------------------
// 
// ---
MbCartPoint3D LineSegment::getWord(const QPoint& p)
{
    Point3DF pWord;
    viewport()->ConvertScreenPointToParallelScreenPlane(MbCartPoint(p.x(), p.y()) , MbCartPoint3D(), pWord);
    return pWord;
}

//-----------------------------------------------------------------------------
// 
// ---
void LineSegment::mousePressEvent(QMouseEvent* event)
{
    if ((event->buttons() & Qt::LeftButton) != 0)
    {
        if (!m_ptrPnt1)
        {
            SceneSegment* rootSegment = sceneContent()->GetRootSegment();
            m_ptrPnt1 = std::unique_ptr<MbCartPoint3D>(new MbCartPoint3D(getWord(event->pos())));
            m_pPhantomGeom = new GeomLineSegmentObject();
            m_pPhantomGeom->SetWireframeColor(VSN::Color(30, 255, 30));
            m_pPhantomGeom->SetLineWidth(4.0);
            m_pPhantomSegmentLine = new SceneSegment(new GeometryRep(m_pPhantomGeom), rootSegment);
            m_pPhantomSegmentLine->SetRenderLayer(1, false);
        }
        else
        {
            m_ptrPnt1.reset();
            update();
        }
    }
    QtOpenGLSceneWidget::mousePressEvent(event);
}

//-----------------------------------------------------------------------------
// 
// ---
void LineSegment::mouseMoveEvent(QMouseEvent* event)
{
    if (m_ptrPnt1)
    {
        m_pPhantomGeom->InitSegment(*m_ptrPnt1, getWord(event->pos()));
        update();
    }
    QtOpenGLSceneWidget::mouseMoveEvent(event);
}

int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("LineSegment");
    app.setOrganizationName("C3DLabs");
    if (!QtVision::activateLicense())
        return 0;
    LineSegment lineSegment;
    // Show window
    QtVision::setWindowPosition(lineSegment);
    lineSegment.show();
    return app.exec();
}
