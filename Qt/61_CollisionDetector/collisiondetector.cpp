#include "collisiondetector.h"
#include "reporter.h"

#include <last.h>


//---------------------------------------------------------------------------------------
//
// ---
CollisionDetector::CollisionDetector(MbAssembly * rootAssembly)
    : m_rootAssembly(rootAssembly)
    , m_collisionDetector(nullptr)
    , m_cdetItems()
    , m_cdetReporter(nullptr)
    , m_itemGroups()
{
    m_collisionDetector = std::make_shared<CdCollisionDetection>();
    C3D_ASSERT(m_rootAssembly != nullptr);
    if (m_rootAssembly == nullptr)
        m_rootAssembly = new MbAssembly;
}

//---------------------------------------------------------------------------------------
// Subscribe to diagnostic information output.
// ---
void CollisionDetector::Subscribe(Reporter* reporter)
{
    m_cdetReporter = reporter;
}

//----------------------------------------------------------------------------------------
// Measure the distance between components.
// ---
void CollisionDetector::MeasureDistance(const CollisionDetectorItem& solid1, const CollisionDetectorItem& solid2,
                                        CdProximityParameters& distPars)
{
    UpdatePlacement(solid1);
    UpdatePlacement(solid2);
    m_collisionDetector->DistanceQuery(solid1.detectorItem, solid2.detectorItem, distPars);
    auto distLog = DistanceLog(solid1, solid2, distPars);
    m_cdetReporter->ReportDistance(distLog);
}

//----------------------------------------------------------------------------------------
// Check scene components for collisions.
// Finds all colliding faces.
// ---
void CollisionDetector::CheckCollisions(cdet_collided_faces& collidedFaces)
{
    collidedFaces.Reset();
    // defining groups in the collision detector
    for (const auto& [groupId, groupItems] : m_itemGroups)
    {
        for (auto groupItem : groupItems)
            collidedFaces.Group(groupId, groupItem);
    }
    // check the components for collisions
    auto result = m_collisionDetector->CheckCollisions(collidedFaces);
    auto collisionLog = CollisionLog(result, collidedFaces);
    m_cdetReporter->ReportCollisionsState(collisionLog);
}

//----------------------------------------------------------------------------------------
// Update the component placement.
// ---
void CollisionDetector::UpdatePlacement(const CollisionDetectorItem& item)
{
    if (item.detectorItem != CDET_NULL)
    {
        auto place = GetPlacement(item.modelItem, item.pathToModelItem);
        auto solidId = m_collisionDetector->SolidIndex(item.detectorItem);
        m_collisionDetector->SetPlacement(solidId, place);
    }
}

//----------------------------------------------------------------------------------------
// Add a component to the group.
// ---
void CollisionDetector::AddToGroup(const MbItem* groupId, const MbItem* groupItem)
{
    m_itemGroups[groupId].push_back(groupItem);
}

//----------------------------------------------------------------------------------------
//  Request a component.
// ---
const CollisionDetectorItem& CollisionDetector::QueryItem(const MbPath& path)
{
    auto [instance, solid] = GetItemByPath(path);
    // The same solid can be present in the scene inside different instances. To add such
    // a solid to the collision detector it's necessary to specify the instance that owns it.
    const MbItem* collidedItem = instance != nullptr ? instance : solid;
    auto iter = m_cdetItems.find(collidedItem);
    // Register the component in the collision detector if it is not registered.
    if (iter == m_cdetItems.end())
    {
        m_cdetItems[collidedItem] = {collidedItem, {}, CDET_NULL};
        auto& item = m_cdetItems[collidedItem];
        if (solid != nullptr)
        {
            item.pathToModelItem = path;
            auto place = GetPlacement(collidedItem, path);
            item.detectorItem = m_collisionDetector->AddSolid(static_cast<const MbSolid&>(*solid), place, collidedItem);
        }
        return item;
    }
    return iter->second;
}

//----------------------------------------------------------------------------------------
// Get the path to the component.
// ---
MbPath CollisionDetector::GetPathToItem(const MbItem* item) const
{
    auto iter = m_cdetItems.find(item);
    return iter != m_cdetItems.end() ? iter->second.pathToModelItem : MbPath();
}

//----------------------------------------------------------------------------------------
// Assembly components iterator. It allows to traverse all components along a given path,
// starting from the root assembly.
// ---
class AssemblyIterator
{
private:
    const MbItem* current;
    const SimpleName* nextName;
    const SimpleName* lastName;
public:
    AssemblyIterator(const MbAssembly* rootAssembly, const MbPath& path)
        : current(rootAssembly), nextName(path.begin()), lastName(path.end()) {}
    void Next()
    {
        switch (current->IsA())
        {
            case st_Assembly: current = static_cast<const MbAssembly*>(current)->SubItem(*nextName); break;
            case st_Instance: current = static_cast<const MbInstance*>(current)->GetItem(); break;
            default: current = nullptr;
        }
        ++nextName;
    }
    const MbItem* Value() const { return current; }
    bool IsOk() const { return nextName != lastName && current != nullptr; }
};

//----------------------------------------------------------------------------------------
// Check if the component has a child and only one.
// ---
static bool HasOneChild(const MbItem* item)
{
    if (item != nullptr)
    {
        return st_Assembly == item->IsA() ? static_cast<const MbAssembly*>(item)->ItemsCount() == 1
                                          : st_Instance == item->IsA();
    }
    return false;
}

//----------------------------------------------------------------------------------------
// Find a scene component by a given path.
// If the component is the only child of the assembly/instance owns it, then that owning
// assembly/instance is also returned.
// ---
std::pair<const MbItem*, const MbItem*> CollisionDetector::GetItemByPath(const MbPath& path) const
{
    AssemblyIterator iter(m_rootAssembly, path);
    const MbItem* prev = nullptr;
    while(iter.IsOk())
    {
        iter.Next();
        const MbItem* item = iter.Value();
        if (item != nullptr && st_Solid == item->IsA())
        {
            return HasOneChild(prev) ? std::make_pair(prev, item)
                                     : std::make_pair(nullptr, item);
        }
        prev = item;
    }
    return {nullptr, nullptr};
}

//----------------------------------------------------------------------------------------
// Get component placement.
// ---
MbPlacement3D CollisionDetector::GetPlacement(const MbItem* item, const MbPath& path) const
{
    MbMatrix3D into, matr;
    const MbItem* current = nullptr;
    AssemblyIterator iter(m_rootAssembly, path);
    while(iter.IsOk() && current != item)
    {
        iter.Next();
        current = iter.Value();
        if (current != nullptr && st_Instance == current->IsA())
        {
            current->GetMatrixInto(matr);
            into *= matr;
        }
    }
    into.Div(matr);
    return {matr};
}

//----------------------------------------------------------------------------------------
// Convert the collision detector result code to a string.
// ---
static std::string ToString(cdet_result res)
{
    switch(res)
    {
        case CDM_RESULT_None: return "CDM_RESULT_None";
        case CDM_RESULT_MeasuringSucceed: return "CDM_RESULT_MeasuringSucceed";
        case CDM_RESULT_NoCollisionDetected: return "CDM_RESULT_NoCollisionDetected";
        case CDM_RESULT_CollisionDetected: return "CDM_RESULT_CollisionDetected";
        case CDM_RESULT_Error: return "CDM_RESULT_Error";
        default: return "CDM_RESULT_Unknown";
    }
}

//----------------------------------------------------------------------------------------
// Diagnostic information about calculating the distance between two components.
// ---
std::string CollisionDetector::DistanceLog(const CollisionDetectorItem& comp1, const CollisionDetectorItem& comp2,
                                           CdProximityParameters& distPars) const
{
    auto solid1Id = m_collisionDetector->SolidIndex(comp1.detectorItem);
    auto solid2Id = m_collisionDetector->SolidIndex(comp2.detectorItem);
    return std::string("Distance: (solid_") + std::to_string(solid1Id) +
           std::string(", solid_") + std::to_string(solid2Id) +
           std::string(") = ") + std::to_string(distPars.theDistance);
}

//----------------------------------------------------------------------------------------
// Diagnostic information about finding collisions between components.
// ---
std::string CollisionDetector::CollisionLog(cdet_result result, const cdet_collided_faces& collidedFaces) const
{
    std::string log = "Collisions: " + ToString(result) + "\n";
    for (const auto [solid, face] : collidedFaces.faces)
    {
        auto solidItem = m_cdetItems.at(static_cast<const MbItem*>(solid)).detectorItem;
        auto solidId = m_collisionDetector->SolidIndex(solidItem);
        c3d::string_t faceName;
        static_cast<const MbFace*>(face)->GetName().ToString(faceName);
        log += "\tsolid_" + std::to_string(solidId) + ": face(" + c3d::WToStdString(faceName) + ")\n";
    }
    return log;
}
