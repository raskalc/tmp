#ifndef __SPECIALGRAVITYPOINTWIDGETS_H
#define __SPECIALGRAVITYPOINTWIDGETS_H

#include <qt_openglwidget.h>
#include <vsn_specialwidgets.h>

using namespace VSN;

/* SpecialGravityPointWidget */
class SpecialGravityPointWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(SpecialGravityPointWidget)
public:
    explicit SpecialGravityPointWidget();
    virtual ~SpecialGravityPointWidget();
public:
    void ChangePrimaryColor(const QColor& color);
    void ChangeColorSphere(const QColor& color);
public Q_SLOTS:
    void UpdateType(int Index);
    void ChangedSize(int nValue);
    void ChangedWidth(int nValue);
protected:
    virtual void initializeGL();
public:
    GravityPointWidget* m_pWidget;
};

#endif // __SPECIALGRAVITYPOINTWIDGETS_H
