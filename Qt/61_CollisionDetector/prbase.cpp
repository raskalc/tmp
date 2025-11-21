#include "prbase.h"

#include <model_entity.h>
#include <mb_class_traits.h>
#include <scenegenerator.h>

#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
PrBase::PrBase(CDetectorSceneWidget* pSceneWidget)
    : VSN::Node()
    , m_bReady(false)
    , m_pSceneWidget(pSceneWidget)
{
}

//-----------------------------------------------------------------------------
// 
// ---
PrBase::~PrBase()
{}

//-----------------------------------------------------------------------------
// 
// ---
void PrBase::SetReady(bool bReady) 
{ 
    if (m_bReady != bReady)
    {
        m_bReady = bReady; 
        emit signalReadyChanged();
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void PrBase::CreateObject()
{
    emit signalReadyChanged();
}

//-----------------------------------------------------------------------------
// 
// ---
void PrBase::CancelObject()
{
    emit signalReadyChanged();
}

//-----------------------------------------------------------------------------
// Perform collision detector calculations specific to the process type.
// --
void PrBase::Evaluate()
{}

//-----------------------------------------------------------------------------
// A main assembly is always contained in the model.
// ---
MbAssembly* PrBase::GetRootAssembly() const
{
    return const_cast<MbAssembly*>(GetMainAssembly(GetSceneWidget()->model()));
}

//-----------------------------------------------------------------------------
//
// ---
static SceneSegment* ComponentSegment(const SceneSegment* globalParent, SceneSegment* pCurrent, SimpleName compName)
{
    SceneSegment* pLocalParent = pCurrent->GetParentSegment();
    if (pLocalParent == nullptr)
        return nullptr;
// TODO   String str = pSegment->GetObjectName();
// TODO   Variant val = pSegment->GetProperty(C3D_PATHITEM_ID);
    if (pLocalParent == globalParent && pCurrent->GetProperty(C3D_PATHITEM_ID) == compName)
        return pCurrent;
    return ComponentSegment(globalParent, pLocalParent, compName);
}

//-----------------------------------------------------------------------------
//
// ---
SceneSegment* PrBase::GetComponentSegment(const MbItem* pComponent, SceneSegment* pCurrent) const
{
    if (pComponent == nullptr || pCurrent == nullptr)
        return nullptr;
    return ::ComponentSegment(m_pSceneWidget->assemblySegment(), pCurrent, pComponent->GetItemName());
}

//-----------------------------------------------------------------------------
//
// ---
CollisionDetector& PrBase::GetCollisionDetector()
{
    VSN_ASSERT( GetSceneWidget() != nullptr && GetSceneWidget()->collisionDetector() != nullptr );
    return *GetSceneWidget()->collisionDetector();
}
