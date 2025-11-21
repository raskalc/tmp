#include "prcheckcollisions.h"

#include <last.h>


//----------------------------------------------------------------------------------------
// Traverse all the components of the assembly in depth and perform the specified operation
// for all solids.
// ---
template <class DetectorOp>
static void TraverseItemTree(const MbItem* item, MbPath& path, DetectorOp detectorOp)
{
    if (item != nullptr)
    {
        path.push_back(item->GetItemName());
        if (st_Assembly == item->IsA())
        {
            auto assembly = static_cast<const MbAssembly*>(item);
            for (size_t i=0; i != assembly->ItemsCount(); ++i)
                TraverseItemTree(assembly->GetItem(i), path, detectorOp);
        }
        else if (st_Instance == item->IsA())
        {
            auto subItem = static_cast<const MbInstance*>(item)->GetItem();
            TraverseItemTree(subItem, path, detectorOp);
        }
        else if (st_Solid == item->IsA())
            detectorOp(path);
        path.pop_back();
    }
}

//----------------------------------------------------------------------------------------
// Find the scene segment that contains the component specified by the path.
// ---
static SceneSegment* TraverseSceneSegments(SceneSegment* sceneSegment, const MbItem* item, MbPath & path)
{
    for (auto child : sceneSegment->GetChildSegments())
    {
        Variant value = child->GetProperty(C3D_PATHITEM_ID);
        if (value.GetUInt() == path[0])
        {
            if (st_Assembly == item->IsA())
            {
                item = static_cast<const MbAssembly*>(item)->SubItem(path[0]);
                sceneSegment = child;
            }
            else if (st_Instance == item->IsA())
            {
                item = static_cast<const MbInstance*>(item)->GetItem();
                sceneSegment = child;
            }
            else if (st_Solid == item->IsA())
            {
                return child;
            }
            else
                return nullptr;
            path.RemoveInd(0);
            return TraverseSceneSegments(sceneSegment, item, path);
        }
    }

    return path.empty() ? sceneSegment : nullptr;
}

//----------------------------------------------------------------------------------------
//
// ---
PrCheckCollisions::PrCheckCollisions(CDetectorSceneWidget::Commands cmd,
                                     CDetectorSceneWidget *pSceneWidget, bool &bRuning)
    : PrBase(pSceneWidget)
    , m_selectedGeom(nullptr)
    , m_collidedFacesRender()
{
    SetCustomKey(NodeKey(cmd));

    Object::Connect(pSceneWidget, &CDetectorSceneWidget::signalCurrentObjectModified,
                    this, &PrCheckCollisions::slotCurrentObjectModified);
    Object::Connect(this, &PrBase::signalReadyChanged,
                    GetSceneWidget(), &CDetectorSceneWidget::slotUpdateCommands);

    pSceneWidget->selectManager()->SetSelectionMode(SelectionManager::NoSelection);
    SetReady(true);
    bRuning = true;
}

//----------------------------------------------------------------------------------------
//
// ---
PrCheckCollisions::~PrCheckCollisions()
{
    GetSceneWidget()->selectManager()->CustomUnselectAll();
    ResetCollidedFaces();
}

//----------------------------------------------------------------------------------------
//
// ---
void PrCheckCollisions::CreateObject()
{
    PrBase::CreateObject();
    if (const MbAssembly* rootAssembly = GetRootAssembly())
    {
        auto& collisionDetector = GetCollisionDetector();
        for (size_t i = 0; i < rootAssembly->ItemsCount(); ++i)
        {
            MbPath path;
            const MbItem* subItem = rootAssembly->GetItem(i);
            // Find all of the solids for each first-level instance and add them to its group.
            TraverseItemTree(subItem, path, [&](const MbPath& p){
                auto& item = collisionDetector.QueryItem(p);
                collisionDetector.AddToGroup(subItem, item.modelItem);
            });
        }
        Evaluate(); // check for collisions
    }
}

//----------------------------------------------------------------------------------------
//
// ---
void PrCheckCollisions::CancelObject()
{
    PrBase::CancelObject();
    m_selectedGeom = nullptr;
    GetSceneWidget()->selectManager()->CustomUnselectAll();
    ResetCollidedFaces();
}

//----------------------------------------------------------------------------------------
// Search for collisions between assembly components.
// ---
void PrCheckCollisions::Evaluate()
{
    auto& collisionDetector = GetCollisionDetector();

    if (m_selectedGeom != nullptr)
    {
        MbPath path;
        // Before searching for collisions, it is necessary to update the placements of all solids
        // belonging to the first-level movable instance.
        TraverseItemTree(m_selectedGeom, path, [&](const MbPath& p){
            auto& item = collisionDetector.QueryItem(p);
            collisionDetector.UpdatePlacement(item);
        });
    }
    cdet_collided_faces collidedFaces;
    collisionDetector.CheckCollisions(collidedFaces);
    PaintCollidedFaces(collidedFaces);
}

//----------------------------------------------------------------------------------------
//
// ---
void PrCheckCollisions::slotCurrentObjectModified(SceneSegment* current)
{
    UpdateSelectedGeom(current);
}

//----------------------------------------------------------------------------------------
// Update information about the first-level instance selected for moving.
// ---
void PrCheckCollisions::UpdateSelectedGeom(SceneSegment* selected)
{
    if (selected != nullptr)
    {
        C3D_ASSERT(GetSceneWidget()->selectManager()->GetSelectionItems().size() == 1);
        Variant value = selected->GetProperty(C3D_PATHITEM_ID);
        m_selectedGeom = GetRootAssembly()->SubItem(value.GetInt());
    }
}

//----------------------------------------------------------------------------------------
// Highlight colliding faces using the select manager.
// ---
void PrCheckCollisions::HighlightCollidedFaces(const cdet_collided_faces& collidedFaces)
{
    auto selectionManager = GetSceneWidget()->selectManager();
    selectionManager->CustomUnselectAll();
    for (auto [appItem, face] : collidedFaces.faces)
    {
        MbPath path = GetCollisionDetector().GetPathToItem(static_cast<const MbItem*>(appItem));
        if (auto* itemSegment = TraverseSceneSegments(GetSceneWidget()->assemblySegment(), GetRootAssembly(), path))
        {
            if(auto* rep = vobject_cast<MathRepresentation*>(itemSegment->GetRepresentation()))
            {
                if(auto* geometry = vobject_cast<MathGeometry*>(rep->GetGeomAt(0)))
                {
                    auto faceId = static_cast<const MbTopologyItem*>(face)->GetName().Hash();
                    auto primitiveId = geometry->QueryGeomByMath(faceId);
                    selectionManager->CustomSelect(itemSegment->GetUniqueKey(), 0, primitiveId.m_id);
                }
            }
        }
    }
}

//----------------------------------------------------------------------------------------
// Repaint colliding faces using the object renderer.
// ---
void PrCheckCollisions::PaintCollidedFaces(const cdet_collided_faces& collidedFaces)
{
    ResetCollidedFaces();
    auto sceneRenders = GetSceneWidget()->sceneContent()->GetContainer();
    for (auto [appItem, face] : collidedFaces.faces)
    {
        MbPath path = GetCollisionDetector().GetPathToItem(static_cast<const MbItem*>(appItem));
        if (auto* itemSegment = TraverseSceneSegments(GetSceneWidget()->assemblySegment(), GetRootAssembly(), path))
        {
            if(auto* rep = vobject_cast<MathRepresentation*>(itemSegment->GetRepresentation()))
            {
                if(auto* geometry = vobject_cast<MathGeometry*>(rep->GetGeomAt(0)))
                {
                    if (RenderObject* renderObj = sceneRenders->GetObjectById(itemSegment->GetUniqueKey()))
                    {
                        auto faceId = static_cast<const MbTopologyItem*>(face)->GetName().Hash();
                        auto primitiveId = geometry->QueryGeomByMath(faceId);
                        m_collidedFacesRender.push_back(renderObj->GetRenderState());
                        m_collidedFacesRender.back()->AddSpecialMaterial(primitiveId.m_id, new Material(Color(255, 0, 0)));
                        m_collidedFacesRender.back()->SetRenderingSpecialState(VSN::SpecialMaterialPrimitiveState);
                    }
                }
            }
        }
    }
}

//----------------------------------------------------------------------------------------
// Reset information about colliding faces.
// ---
void PrCheckCollisions::ResetCollidedFaces()
{
    for(auto renderState : m_collidedFacesRender)
        renderState->ClearSpecialMaterials();
    m_collidedFacesRender.clear();
}
