#ifndef __VSN_PRREPOSITION_H
#define __VSN_PRREPOSITION_H

#include <scenegenerator.h>
#include "prbase.h"

VSN_USE_NAMESPACE

/////////////////////////////////////////////////////////////////////////////////////////
//
// Process of the component repositioning under the collision detection control.
//
/////////////////////////////////////////////////////////////////////////////////////////
class PrReposition : public PrBase
{
    VSN_OBJECT(PrReposition)
public:
    explicit PrReposition(CDetectorSceneWidget::Commands cmd, 
                          CDetectorSceneWidget* pSceneWidget, bool& bRuning);
    virtual ~PrReposition();
public:
    inline SceneSegment* GetCurrentSceneSegment() const;
    VSN_SIGNAL(Public, ObjectTransformed, void ObjectTransformed());
protected:
    void slotCurrentObjectModified(SceneSegment* pSegment);
    void slotTransformObject(SceneWidget* pWidget);
    void slotStartProcessWidget(SceneWidget* pWidget);
    void slotStopProcessWidget(SceneWidget* pWidget);
private:
    void UpdateSelected(SceneSegment* pCurrentSeg);
public:
    virtual void CreateObject() override;
    virtual void CancelObject() override;
protected:
    void SetEnabledFindProcesses(bool bEnabled);
protected:
    WidgetProcess* CreateCurveMoveProcess(SPtr<const MbCurve3D> curve, bool local = true);
    WidgetProcess* CreateRotateProcess(const MbAxis3D& axis);
    std::shared_ptr<Widget3DModel> CreateBaseModel();

private:
    MbInstance* m_pCurrentComp;
    SceneSegment* m_pCurrentSeg;

    SceneWidget* m_pTransformWidget;
    WidgetProcess* m_pMoveProcessX;
    WidgetProcess* m_pMoveProcessY;
    WidgetProcess* m_pMoveProcessZ;

    WidgetProcess* m_pRotateProcessX;
    WidgetProcess* m_pRotateProcessY;
    WidgetProcess* m_pRotateProcessZ;
private:
    VSN_DISABLE_COPY(PrReposition)
};


// ---
inline SceneSegment* PrReposition::GetCurrentSceneSegment() const
{
    return m_pCurrentSeg;
}

#endif // __VSN_PRREPOSITION_H
