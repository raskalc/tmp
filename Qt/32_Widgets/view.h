#ifndef __VIEW_H
#define __VIEW_H

#include <qt_openglwidget.h>
#include <vsn_widgets.h>
#include <vsn_prchangewidget.h>

namespace VSN {

class SceneEditor;
class WidgetProcess;

//------------------------------------------------------------------------------
/**
    Пользовательский роцесс демонстрирующий перемещение виджета легенды
*/
// ---
class MyProcess : public WidgetProcess
{
public:
    MyProcess(Node * owner = nullptr);
public:
    /// \ru Событие запуска процесса. \en . \~
    virtual void EvStart(const WidgetEvent & ev);
    /// \ru Событие перемещения виджета при помощи курсора мыши. \en . \~
    virtual void EvMove(const WidgetEvent & ev);
    /// \ru Событие остановки процесса. \en . \~
    virtual void EvStop() {};
public:
    // дополнительные сообщения
    virtual void EvHoverEnter(const WidgetEvent& ev) { VSN_UNUSED(ev); };
    virtual void EvHoverLeave() {};
    virtual void EvHoverMove(const WidgetEvent& ev) { VSN_UNUSED(ev); };
    virtual void EvMouseDown(const WidgetEvent& ev, int flags) { VSN_UNUSED(ev); VSN_UNUSED(flags); };
    virtual void EvMouseUp(const WidgetEvent& ev, int flags) { VSN_UNUSED(ev); VSN_UNUSED(flags); };
    virtual void EvMouseDblClick(const WidgetEvent& ev, int flags) { VSN_UNUSED(ev); VSN_UNUSED(flags); };
private:
    PointI m_touchPoint;
    PointI m_leftTop;
    SizeI m_size;
};

enum OrientationWidget
{
    Triad,
    Box
};

//------------------------------------------------------------------------------
/** 
    Окно предназначеное для оторажение графической сцены.
    В данном классе деманстрируеться создание пользовательского виджета ориентации сцены, а так же виджета легенды.
    К виджету ориентации сцены привязаны процессы предоставляющие пользователю возможность устанавливать стандарные ориентации вида при помощи виджета.
    В cpp реализован пользовательский процесс для перемещения легенды по экрану.
*/
// ---
class SceneView : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(SceneView);
public:
    SceneView();
    ~SceneView(){};
public:
    void setOrientationWidget(OrientationWidget);
protected:
    VSN_SLOT(Public, OnFront, void OnFront(WidgetBase*));
    VSN_SLOT(Public, OnRear,  void OnRear(WidgetBase*));
    VSN_SLOT(Public, OnTop,   void OnTop(WidgetBase*));
    VSN_SLOT(Public, OnBottom,void OnBottom(WidgetBase*));
    VSN_SLOT(Public, OnLeft,  void OnLeft(WidgetBase*));
    VSN_SLOT(Public, OnRight, void OnRight(WidgetBase*));
protected:
    virtual void initializeGL();
private:
    void onHoverElement(int widget, int element);
    void showToolTip(const QString & text);
    void hideToolTip();
private:
    // виджет ориентации вида
    std::unique_ptr<ViewWidget> m_pOrientationWidget;
    // виджет легенды
    std::unique_ptr<ViewWidget> m_pLegendWidget;
    // процессы для управления ориентацией сцены
    WidgetProcessPtr m_frontOrientation;
    WidgetProcessPtr m_rearOrientation;
    WidgetProcessPtr m_leftOrientation;
    WidgetProcessPtr m_righttOrientation;
    WidgetProcessPtr m_bottomOrientation;
    WidgetProcessPtr m_topOrientation;
    // процесс для перемещения виджета
    std::unique_ptr<MyProcess> m_legendMove;
};

} // namespace VSN

#endif