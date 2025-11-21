#ifndef __VSN_SCENEMODIFIER_H
#define __VSN_SCENEMODIFIER_H

#include <qt_openglwidget.h>
#include <op_swept_parameter.h>
#include <mb_operation_result.h>

using namespace VSN;

namespace VSN {
    class SphereRep;
} // namespace VSN

///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
class SceneModifier : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit SceneModifier(QWidget* parent = nullptr);
    virtual ~SceneModifier();
public:
    double depthExtrusion() const;
    double angleExtrusion() const;
public:
    void createScene();
    void createExtrusionSolid();
    void clearGeometry();
private:
    virtual void initializeGL();
Q_SIGNALS:
    void setValue(double val);
public Q_SLOTS:
    void depthChanged(double);
    void angleChanged(double);
    void createOperation();
protected:
    bool m_bIsCreated;
    MbResultType m_bResult;
    double m_angleValidValue;
    double m_angleExtrusion;
    double m_depthExtrusion;
    MbSolid* m_pResSolid;
    MbPlacement3D m_place;
    MathRepresentation* m_pMathRep;
    SceneSegment* m_pEditSegment;
    PArray<MbSNameMaker>* m_pNameMakers;
    ExtrusionValues* m_pExtParams;
    MbSweptData* m_pCurves;
private:
    Q_DISABLE_COPY(SceneModifier)
};

#endif // __VSN_SCENEMODIFIER_H
