#ifndef __COLLISIONDETECTOR_H
#define __COLLISIONDETECTOR_H

#include <assembly.h>
#include <cdet_utility.h>


class Reporter;


//////////////////////////////////////////////////////////////////////////////////////////
//
// This structure encapsulates the representation of a component in a 3D model and its
// representation in a collision detector.
//
//////////////////////////////////////////////////////////////////////////////////////////
struct CollisionDetectorItem
{
    const MbItem* modelItem; //< scene component
    MbPath pathToModelItem; //< path to component starting from root assembly
    cdet_item detectorItem; //< id of component in collision detector
};

//////////////////////////////////////////////////////////////////////////////////////////
//
//  This class is responsible for direct interaction with the collision detector. It
//  allows you to evaluate assembly components for collisions, as well as measure the
//  distance between them. To do this, the class provides a high-level interface in the
//  types of the application domain, encapsulating a low-level interaction with the
//  collision detector library.
//
//////////////////////////////////////////////////////////////////////////////////////////
class CollisionDetector
{
    using CollisionDetectorPtr = std::shared_ptr<CdCollisionDetection>;

public:
    explicit CollisionDetector(MbAssembly*);
public:
    // Measure the distance between components.
    void MeasureDistance(const CollisionDetectorItem&, const CollisionDetectorItem&, CdProximityParameters& distPars);
    // Check scene components for collisions.
    void CheckCollisions(cdet_collided_faces&);
    // Request a component. At the first request, the component will be registered in the collision detector.
    const CollisionDetectorItem& QueryItem(const MbPath&);
    // Get the path to the component.
    MbPath GetPathToItem(const MbItem*) const;
    // Update the component placement.
    void UpdatePlacement(const CollisionDetectorItem&);
    // Add a component to the group.
    void AddToGroup(const MbItem* groupId, const MbItem* groupItem);
    // Subscribe to diagnostic information output.
    void Subscribe(Reporter*);
private:
    std::pair<const MbItem*, const MbItem*> GetItemByPath(const MbPath&) const;
    MbPlacement3D GetPlacement(const MbItem*, const MbPath&) const;
    std::string DistanceLog(const CollisionDetectorItem&, const CollisionDetectorItem&, CdProximityParameters& distPars) const;
    std::string CollisionLog(cdet_result, const cdet_collided_faces&) const;
private:
    SPtr<MbAssembly> m_rootAssembly;  //< root assembly
    CollisionDetectorPtr m_collisionDetector; //< collision detector
    std::map<const MbItem*, CollisionDetectorItem> m_cdetItems; //< components registered in the collision detector
    std::map<const MbItem*, std::vector<const MbItem*>> m_itemGroups; //< component groups
    Reporter* m_cdetReporter; //< collision detector log reporter.
};

#endif //__COLLISIONDETECTOR_H
