#ifndef __VIEW_H
#define __VIEW_H

#include <optional>
#include <qt_openglwidget.h>
#include <vsn_brush.h>
#include <vsn_renderscreen.h>
#include <vsn_selectionmanager.h>
#include "qt_resstream.h"

inline Image LoadResourceImage(const std::string & resource)
{
    QtVision::QtResStream  stream(resource.c_str());
    return Image(stream);
}

class SketchEditor;
///////////////////////////////////////////////////////////////////////////////
//
// Создание сцены из математических объектов
//
///////////////////////////////////////////////////////////////////////////////
class SceneView : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:

    SceneView();
public:
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void resizeEvent(QResizeEvent *event) override;
    SketchEditor* editor = nullptr;
    Q_SIGNALS:
        void  hover3D(const MbLine3D & line);
    void  select3D(const MbLine3D & line);
    void  resized();
private:
    void _GetRay(const MbCartPoint & screen, MbLine3D & ray );
    void _RefreshGui();
private:
    std::unique_ptr<RenderScreen> m_logoScreen;
    VSN::Image m_c3dlabsLogo = LoadResourceImage(":/res/logo.png");
};

#endif