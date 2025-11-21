#ifndef __VSN_PRCHECKCOLLISIONS_H
#define __VSN_PRCHECKCOLLISIONS_H

#include <scenegenerator.h>
#include "prbase.h"
#include "collisiondetector.h"

VSN_USE_NAMESPACE

/////////////////////////////////////////////////////////////////////////////////////////
//
// This class describes the process responsible for checking collisions between assembly
// components.
//
/////////////////////////////////////////////////////////////////////////////////////////
class PrCheckCollisions : public PrBase
{
    VSN_OBJECT(PrCheckCollisions)
public:
    PrCheckCollisions(CDetectorSceneWidget::Commands cmd, CDetectorSceneWidget* pSceneWidget, bool& bRuning);
    virtual ~PrCheckCollisions();
public:
    void CreateObject() override;
    void CancelObject() override;
    void Evaluate() override;  //< Search for collisions between assembly components.
protected:
    void slotCurrentObjectModified(SceneSegment*);
private:
    void UpdateSelectedGeom(SceneSegment*); // Update information about the first-level instance selected for moving.
    void HighlightCollidedFaces(const cdet_collided_faces&);
    void PaintCollidedFaces(const cdet_collided_faces&);
    void ResetCollidedFaces(); // Reset information about colliding faces.
private:
    const MbItem* m_selectedGeom; //< Movable component. It is always a first-level instance.
    std::vector<RenderState*> m_collidedFacesRender; //< Renderers of colliding faces.
private:
    VSN_DISABLE_COPY(PrCheckCollisions);
};


#endif //__VSN_PRCHECKCOLLISIONS_H
