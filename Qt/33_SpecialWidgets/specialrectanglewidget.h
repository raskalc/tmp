#ifndef __SPECIALRECTANGLEWIDGET_H
#define __SPECIALRECTANGLEWIDGET_H

#include <qt_openglwidget.h>
#include <vsn_specialwidgets.h>

using namespace VSN;

class ProcessSpecialRectangleWidget;

/* SpecialWidgets */
class SpecialRectangleWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
        VSN_OBJECT(SpecialRectangleWidget)
public:
    explicit SpecialRectangleWidget();
    virtual ~SpecialRectangleWidget();
public:
    void ChangeColorFill(const QColor& color);
    void ChangeColorBorder(const QColor& color);
    void ChangeColorCross(const QColor& color);
    void ChangeColorFillReverse(const QColor& color);
    void ChangeColorBorderReverse(const QColor& color);
    void ChangeColorCrossReverse(const QColor& color);
    void EnableChangedCross(int value);
    void SlotModifyProcess();
    void SlotDeactivatedProcess();
Q_SIGNALS:
    void valueConvertBeginPointX(const QString& x);
    void valueConvertBeginPointY(const QString& x);
    void valueConvertEndPointX(const QString& y);
    void valueConvertEndPointY(const QString& y);
    void valueConvertCenterPointX(const QString& z);
    void valueConvertCenterPointY(const QString& z);
public Q_SLOTS:
    void changedColorFillAlpha(int nValue);
    void changedColorFillReverseAlpha(int nValue);
    void changedWidthBorder(int nValue);
protected:
    virtual void initializeGL();
private:
    RectangleWidget* m_pWidget;
    ProcessSpecialRectangleWidget* m_pProcessSpecialRectangleWidget;
    LabelGeometry* m_pTextGeometry;
    int m_ColorFillAlpha;
    int m_ColorFillReverseAlpha;
};

class ProcessSpecialRectangleWidget : public Essence
{
    VSN_OBJECT(ProcessSpecialRectangleWidget);
public:
    /// \ru Конструктор для внутреннего использования. \en NO TRANSLATION. \~ 
    ProcessSpecialRectangleWidget(GraphicsScene* pGraphicsScene, RectangleWidget* pWidget, Node* parent = nullptr);
    /// \ru Деструктор. \en Destructor. \~ 
    virtual ~ProcessSpecialRectangleWidget();
public:
    bool IsActive() const;
public:
    VSN_SIGNAL(Public, signalDeactivated, void signalDeactivated())
public:
    /// \ru Слот для активизации и инициализации данного процесса. \en NO TRANSLATION. \~
    VSN_SLOT(Public, slotActiveModified, void slotActiveModified(bool bIsActive))
protected:
    /// \ru Слот принимает события от манипулятора мышь. \en NO TRANSLATION. \~
    VSN_SLOT(Protected, slotMouseMove, void slotMouseMove(MouseEventObject* pMouse))
private:
    RectangleWidget* m_pWidget;

    MouseEventHandler* m_pMouseHandler;
    MouseDevice* m_pMouseDevice;

    Command* m_pActiveMouseButtonCommand;
    InputCommand* m_pActiveMouseButtonInput;

    CommandContainer* m_pCommandContainer;

    GraphicsScene* m_pGraphicsScene;

    PointF m_pntBegin;
    PointF m_pntEnd;

    bool m_bIsActive;
    bool m_pSuspend;
};

#endif // __SPECIALRECTANGLEWIDGET_H
