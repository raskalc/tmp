#ifndef __SPECIALPLACEMENTWIDGET_H
#define __SPECIALPLACEMENTWIDGET_H

#include <qt_openglwidget.h>
#include <vsn_specialwidgets.h>

using namespace VSN;
/* PlacementWidget */
class SpecialPlacementWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(SpecialPlacementWidget)
public:
    explicit SpecialPlacementWidget();
    virtual ~SpecialPlacementWidget();
public:
    void ChangeColorO(const QColor& color);
    void ChangeColorX(const QColor& color);
    void ChangeColorY(const QColor& color);
    void ChangeColorZ(const QColor& color);
    void ChangeHightLight(const QColor& color);
    void enableChangedO(int);
    void enableChangedX(int);
    void enableChangedY(int);
    void enableChangedZ(int);
    void SlotModify(SceneWidget* item);
    void SetChecked(bool checked);
public:
    MbSolid* Evolution();
    void CreateCurv();
public slots:
    void ChangedRadiusOrg(int nValue);
    void ChangedLengthX(int nValue);
    void ChangedLengthY(int nValue);
    void ChangedLengthZ(int nValue);
Q_SIGNALS:
    void valueConvertXChanged(const QString& x);
    void valueConvertYChanged(const QString& y);
    void valueConvertZChanged(const QString& z);
    void valueChangedState(bool bValue);
    void valueChangedLength(int nValue);
public Q_SLOTS:
    void UpdateScene(int);
public:
    VSN_SLOT(Public, valueConvertXYZChanged, void valueConvertXYZChanged(const Point3DF& pnt))
protected:
    virtual void initializeGL();
public:
    PlacementWidget* m_pWidget;
    SceneSegment* m_pCurentSegment;
    SceneSegment* m_pCurvSegment;
    MathRepresentation* m_pRepEvolution;
    SPtr<MbNurbs3D> m_ptrSourceCurve;
    double m_trimValue;
    int m_nState;
};

#endif // __SPECIALPLACEMENTWIDGET_H
