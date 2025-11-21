#include "view.h"

#include <qevent.h>
#include <vsn_prchangewidget.h>
#include <vsn_widgets.h>
#include <vsn_painter.h>
#include <qt_resstream.h>
#include <QToolTip>

#include "utils.h"

#include <last.h>

namespace VSN {

//-----------------------------------------------------------------------------
// 
// ---
MyProcess::MyProcess(Node* owner)
    : WidgetProcess(owner)
{
}

//-----------------------------------------------------------------------------
// 
// ---
void MyProcess::EvStart(const WidgetEvent & ev)
{
    ViewWidget & viewWidget = static_cast<ViewWidget&>(ev.widget);
    // крайняя верхняя, левая точка виджета
    m_leftTop = { viewWidget.GetLeftMargin(), viewWidget.GetTopMargin() };
    m_touchPoint = { ev.screenPoint.GetX() - m_leftTop.GetX(), ev.screenPoint.GetY() - m_leftTop.GetY() };
    // запомним размер виджета
    m_size = SizeI(viewWidget.GetWidth(), viewWidget.GetHeight());
}

//-----------------------------------------------------------------------------
// 
// ---
void MyProcess::EvMove(const WidgetEvent & ev)
{
    ViewWidget& viewWidget = static_cast<ViewWidget&>(ev.widget);
    int left = std::max(0,ev.screenPoint.GetX() - m_touchPoint.GetX());
    int top = std::max(0, ev.screenPoint.GetY() - m_touchPoint.GetY());
    viewWidget.SetMargin(left, top);
}

//-----------------------------------------------------------------------------
// 
// ---
std::shared_ptr<WidgetCanvasModel> resourceModel(const QString & path)
{
    std::shared_ptr<WidgetCanvasModel> pModel(new WidgetCanvasModel);
    Painter p(pModel->GetCanvas());
    QtVision::QtResStream stream(path);
    p.DrawImage({}, Image(stream));
    return pModel;
}

//-----------------------------------------------------------------------------
//
// ---
SceneView::SceneView()
{
    viewport()->SetBackgroundColour(Color(74, 74, 74));
    QtVision::createProcessesCameraControls(graphicsEngine(), QtVision::pt_AllProcess );
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);

    // create abd assign touch processes
    m_frontOrientation = createTouchProcess(nullptr);
    m_rearOrientation = createTouchProcess(nullptr);
    m_leftOrientation = createTouchProcess(nullptr);
    m_righttOrientation = createTouchProcess(nullptr);
    m_bottomOrientation = createTouchProcess(nullptr);
    m_topOrientation = createTouchProcess(nullptr);

    // connect activate signal
    Object::Connect(static_cast<TouchWidgetProcess*>(m_leftOrientation.get()), &TouchWidgetProcess::OnClick, this, &SceneView::OnLeft);
    Object::Connect(static_cast<TouchWidgetProcess*>(m_righttOrientation.get()), &TouchWidgetProcess::OnClick, this, &SceneView::OnRight);
    Object::Connect(static_cast<TouchWidgetProcess*>(m_frontOrientation.get()), &TouchWidgetProcess::OnClick, this, &SceneView::OnFront);
    Object::Connect(static_cast<TouchWidgetProcess*>(m_rearOrientation.get()), &TouchWidgetProcess::OnClick, this, &SceneView::OnRear);
    Object::Connect(static_cast<TouchWidgetProcess*>(m_topOrientation.get()), &TouchWidgetProcess::OnClick, this, &SceneView::OnTop);
    Object::Connect(static_cast<TouchWidgetProcess*>(m_bottomOrientation.get()), &TouchWidgetProcess::OnClick, this, &SceneView::OnBottom);
    // connect tips signals
    Object::Connect(static_cast<TouchWidgetProcess*>(m_leftOrientation.get()), &TouchWidgetProcess::OnHoverDelayEnter, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, 0, 0)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_righttOrientation.get()), &TouchWidgetProcess::OnHoverDelayEnter, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, 0, 1)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_frontOrientation.get()), &TouchWidgetProcess::OnHoverDelayEnter, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, 0, 2)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_rearOrientation.get()), &TouchWidgetProcess::OnHoverDelayEnter, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, 0, 3)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_topOrientation.get()), &TouchWidgetProcess::OnHoverDelayEnter, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, 0, 4)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_bottomOrientation.get()), &TouchWidgetProcess::OnHoverDelayEnter, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, 0, 5)));

    Object::Connect(static_cast<TouchWidgetProcess*>(m_leftOrientation.get()), &TouchWidgetProcess::OnHoverLeave, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, -1, -1)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_righttOrientation.get()), &TouchWidgetProcess::OnHoverLeave, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, -1, -1)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_frontOrientation.get()), &TouchWidgetProcess::OnHoverLeave, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, -1, -1)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_rearOrientation.get()), &TouchWidgetProcess::OnHoverLeave, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, -1, -1)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_topOrientation.get()), &TouchWidgetProcess::OnHoverLeave, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, -1, -1)));
    Object::Connect(static_cast<TouchWidgetProcess*>(m_bottomOrientation.get()), &TouchWidgetProcess::OnHoverLeave, this, std::function<void()>(std::bind(&SceneView::onHoverElement, this, -1, -1)));

    setOrientationWidget(OrientationWidget::Triad);

    // Create a widget with legend image
    std::shared_ptr<WidgetCanvasModel> pLegendModel(resourceModel(":/res/layerImage.png"));
    pLegendModel->SetHighlightColor(Color(0, 0, 0, 0));
    m_pLegendWidget.reset(new VSN::ViewWidget(pLegendModel, *viewport()));
    m_pLegendWidget->SetMargin(5,5);

    m_legendMove.reset(new MyProcess());
    m_pLegendWidget->AssignProcess(0, m_legendMove.get());
    graphicsView()->SetSmoothTransition(true);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    if (pMarker) pMarker->SetVisible(false);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::setOrientationWidget(OrientationWidget widget)
{
    // make view widget
    m_pOrientationWidget.reset(new VSN::ViewWidget(widget == OrientationWidget::Box ? DefaultModles::GetBoxModel() : DefaultModles::baseModel, *viewport()));
    // change default screeen size
    m_pOrientationWidget->SetWidth(125);
    m_pOrientationWidget->SetHeight(125);
    // set screen position
    m_pOrientationWidget->SetMargin(-1, 5, 5);

    m_pOrientationWidget->AssignProcess(wLeft, m_leftOrientation.get());
    m_pOrientationWidget->AssignProcess(wRight, m_righttOrientation.get());
    m_pOrientationWidget->AssignProcess(wFront, m_frontOrientation.get());
    m_pOrientationWidget->AssignProcess(wRear, m_rearOrientation.get());
    m_pOrientationWidget->AssignProcess(wTop, m_topOrientation.get());
    m_pOrientationWidget->AssignProcess(wBottom, m_bottomOrientation.get());
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::OnFront(WidgetBase*)
{
    bool rear = QGuiApplication::keyboardModifiers().testFlag(Qt::ControlModifier);
    graphicsView()->SetOrientationCamera(rear ? Orientation::Rear : Orientation::Front, false);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::OnRear(WidgetBase*)
{
    bool rear = !QGuiApplication::keyboardModifiers().testFlag(Qt::ControlModifier);
    graphicsView()->SetOrientationCamera(rear ? Orientation::Rear : Orientation::Front, false);
}


//-----------------------------------------------------------------------------
//
// ---
void SceneView::OnLeft(WidgetBase*)
{
    bool left = !QGuiApplication::keyboardModifiers().testFlag(Qt::ControlModifier);
    graphicsView()->SetOrientationCamera(left ? Orientation::Left:Orientation::Right, false);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::OnRight(WidgetBase*)
{
    bool left = QGuiApplication::keyboardModifiers().testFlag(Qt::ControlModifier);
    graphicsView()->SetOrientationCamera(left ? Orientation::Left : Orientation::Right, false);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::OnBottom(WidgetBase*)
{
    bool down = !QGuiApplication::keyboardModifiers().testFlag(Qt::ControlModifier);
    graphicsView()->SetOrientationCamera(down ? Orientation::Down : Orientation::Up, false);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::OnTop(WidgetBase*)
{
    bool down = QGuiApplication::keyboardModifiers().testFlag(Qt::ControlModifier);
    graphicsView()->SetOrientationCamera(down ? Orientation::Down : Orientation::Up, false);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::showToolTip(const QString & text)
{
    QToolTip::showText(QCursor::pos(),text);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::hideToolTip()
{
    QToolTip::hideText();
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneView::onHoverElement(int widget, int element)
{
    if( widget == -1 )
        hideToolTip();

    switch (element)
    {
        case 0: showToolTip("Rotate to the left"); break;
        case 1: showToolTip("Rotate to the right"); break;
        case 2: showToolTip("Rotate to the front"); break;
        case 3: showToolTip("Rotate to the rear"); break;
        case 4: showToolTip("Rotate to the top"); break;
        case 5: showToolTip("Rotate to the bottom"); break;
        default: break;
    }
}


} // namespace VSN
