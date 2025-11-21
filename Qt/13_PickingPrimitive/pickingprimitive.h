#ifndef __PICKINGPRIMITIVE_H
#define __PICKINGPRIMITIVE_H

#include <model_entity.h>
#include <scenegenerator.h>
#include <qt_openglwidget.h>

using namespace VSN;

/* PickingPrimitive */
class PickingPrimitive : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit PickingPrimitive();
    virtual ~PickingPrimitive();
public:
    bool isValid() const;
protected:
    virtual void initializeGL();
protected:
    void slotFinishBuildRep();
    void slotObjectHoverMove(PickSelectionEventPtr event);
Q_SIGNALS:
    void setNodeKey(const QString& text);
    void setBodyIdx(const QString& text);
    void setPrimId (const QString& text);
    void setMathPathIds(const QString& text);
    void setMathPrimId(const QString& text);
    void setTypePrim(const QString& text);
private:
    SPtr<MbModel> m_model;
    SceneGenerator* m_pSceneGenerator;
    NodeKey m_currentSegmentId;
    uint m_currenyindexBody;
    uint m_currentPrimitiveId;
};

#endif // __PICKINGPRIMITIVE_H
