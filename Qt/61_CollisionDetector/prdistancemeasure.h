#ifndef __VSN_PRDISTANCEMEASURE_H
#define __VSN_PRDISTANCEMEASURE_H

#include <scenegenerator.h>
#include "prbase.h"
#include "collisiondetector.h"

class CdProximityParameters;

VSN_USE_NAMESPACE

/////////////////////////////////////////////////////////////////////////////////////////
//
// The class describes the process responsible for measuring the distance between two
// components.
//
/////////////////////////////////////////////////////////////////////////////////////////
class PrDistanceMeasure : public PrBase
{
    VSN_OBJECT(PrDistanceMeasure)

public:
    PrDistanceMeasure(CDetectorSceneWidget::Commands cmd, CDetectorSceneWidget* pSceneWidget, bool& bRuning);
    virtual ~PrDistanceMeasure();
public:
    void CreateObject() override;
    void CancelObject() override;
    void Evaluate() override; //< Measure the distance between two components.
protected:
    void slotItemSelectModified();
private:
    void UpdateSelectedGeoms(); // Update information about selected objects.
    bool InitMeasuredGeoms();
    MbPlane DimensionPlane(const CdProximityParameters&) const; // Calculate the plane in which the dimension annotation will be drawn.
    LinearDimensionRep* DimensionRep();
private:
    CollisionDetectorItem m_from; //< The component from which distance is measured.
    CollisionDetectorItem m_to; //< The component to which the distance is measured.
    std::vector<MbPath> m_selectedGeoms; //< User selected components.
    SceneSegment* m_distanceSegment; //< A scene segment responsible for rendering the distance between components.
private:
    VSN_DISABLE_COPY(PrDistanceMeasure);
};


#endif //__VSN_PRDISTANCEMEASURE_H
