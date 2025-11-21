#include "view.h"

#include <qevent.h>
#include <cur_line3d.h>
#include <vsn_prchangewidget.h>
#include "editor.h"
#include <last.h>


//-----------------------------------------------------------------------------
//
// ---
SceneView::SceneView()
{
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    m_logoScreen.reset(new RenderScreen());

    /// make layer for drawing the logo c3d
    RenderLayerSettings gui2d_layer;
    gui2d_layer.m_customRender = [this](RenderContext & c)
    {
        m_logoScreen->Render(c);
    };

    graphicsView()->GetGraphicsScene()->SetRenderLayerSettings(10, gui2d_layer);

    /// make process for manage camera
    QtVision::createProcessesCameraControls(graphicsEngine(), { QtVision::pt_AllProcess });

    m_c3dlabsLogo = m_c3dlabsLogo.GetGray();
    m_c3dlabsLogo = m_c3dlabsLogo.GetDark(200);
}

//-----------------------------------------------------------------------------
//  makes the ray in the 3d scene, which has a start at a point on the screen and is directed into the screen
// ---
void SceneView::_GetRay( const MbCartPoint & point, MbLine3D & ray)
{
    MbCartPoint3D screen_origin(point.x, point.y, 0.0);
    MbCartPoint3D screen_dir(point.x, point.y, 1.0);
    Point3DF world_origin;
    Point3DF world_dir;
    viewport()->ScreenPointToWorldPoint(screen_origin, world_origin);
    viewport()->ScreenPointToWorldPoint(screen_dir, world_dir);

    MbVector3D v(world_origin, world_dir);
    v.Normalize();

    ray.Init(world_origin, world_dir);
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::_RefreshGui()
{
    if (m_logoScreen)
    {
        float h = static_cast<float>(height());
        Painter painter(m_logoScreen->GetCanvas());
        painter.DrawImage({ 10.0f, h - m_c3dlabsLogo.GetHeight() - 10.0f }, m_c3dlabsLogo);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::resizeEvent(QResizeEvent *event)
{
    QtVision::QtOpenGLSceneWidget::resizeEvent(event);
    _RefreshGui();
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        MbLine3D line;
        _GetRay(MbCartPoint(MbCartPoint(event->x(), event->y())), line);
        emit select3D(line);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void SceneView::mouseMoveEvent(QMouseEvent *event)
{
    if (!event->buttons() & Qt::LeftButton)
    {
        MbLine3D line;
        _GetRay(MbCartPoint(MbCartPoint(event->x(), event->y())), line);
        emit hover3D(line);
    }
}
