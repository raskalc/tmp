#ifndef __VSN_PRBASE_H
#define __VSN_PRBASE_H

#include <vsn_node.h>
#include "cdetectorwidget.h"

VSN_USE_NAMESPACE

enum DefaultItems
{
    Origin = 0,
    wRight,
    wTop,
    wFront,
    wLeft,
    wBottom,
    wRear,
    TorusX,
    TorusY,
    TorusZ,
};

///////////////////////////////////////////////////////////////////////////////
// 
// Base class for input processes, adding and editing model objects.
// 
///////////////////////////////////////////////////////////////////////////////
class PrBase : public VSN::Node
{
    VSN_OBJECT(PrBase)
public:
    explicit PrBase(CDetectorSceneWidget* pSceneWidget);
    virtual ~PrBase();
public:
    inline bool IsReady() const { return m_bReady; }
    void SetReady(bool bReady);
public:
    virtual void CreateObject();
    virtual void CancelObject();
    virtual void Evaluate();  // Perform collision detector calculations specific to the process type.
public:
    VSN_SIGNAL(Public, signalReadyChanged, void signalReadyChanged())
protected:
    CDetectorSceneWidget* GetSceneWidget() const { return m_pSceneWidget; }
    MbAssembly* GetRootAssembly() const;
    SceneSegment* GetComponentSegment(const MbItem* pComponent, SceneSegment* pCurrent) const;
    CollisionDetector& GetCollisionDetector();
private:
    bool m_bReady;
    CDetectorSceneWidget* m_pSceneWidget;
private:
    VSN_DISABLE_COPY(PrBase);
};

#endif // __VSN_PRBASE_H
