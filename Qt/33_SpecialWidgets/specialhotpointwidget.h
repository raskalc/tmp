#ifndef __SPECIALWIDGETS_H
#define __SPECIALWIDGETS_H

#include <qt_openglwidget.h>
#include <vsn_specialwidgets.h>

using namespace VSN;
/* SpecialWidgets */
class SpecialHotPointWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(SpecialHotPointWidget)
public:
    explicit SpecialHotPointWidget();
    virtual ~SpecialHotPointWidget();
public:
    void ChangeColor(const QColor& color);
    void ChangeHightLight(const QColor& color);
    void SlotModify(SceneWidget* item);
    void SetChecked(bool checked);
public slots:
    void ChangedSize(int nValue);
Q_SIGNALS:
    void valueConvertXChanged(const QString& x);
    void valueConvertYChanged(const QString& y);
    void valueConvertZChanged(const QString& z);
public Q_SLOTS:
    void UpdateScene(int Index);
    void UpdateType(int Index);
public:
    VSN_SLOT(Public, valueConvertXYZChanged, void valueConvertXYZChanged(const Point3DF& pnt))
protected:
    virtual void initializeGL();
private:
    MbSurface* CreateSurface();
public:
    HotPointWidget* m_pWidget;
    SceneSegment* m_pCurentSegment;
};

#endif // __SPECIALWIDGETS_H
