#include "prdistancemeasure.h"
#include "collisiondetector.h"
#include "vsn_lineardimensiongeometry.h"

#include <last.h>

//----------------------------------------------------------------------------------------
//
// ---
PrDistanceMeasure::PrDistanceMeasure(CDetectorSceneWidget::Commands cmd,
                                     CDetectorSceneWidget* pSceneWidget, bool& bRuning)
    : PrBase(pSceneWidget)
    , m_from{nullptr, MbPath(), CDET_NULL}
    , m_to{nullptr, MbPath(), CDET_NULL}
    , m_selectedGeoms()
    , m_distanceSegment(nullptr)
{
    SetCustomKey(NodeKey(cmd));

    LinearDimensionRep* distanceRep = GeometryFactory::Instance()->CreateLinearDimension();
    distanceRep->GetGeomAt(0)->SetPen(Pen(Color(50, 200, 60), 2.5f));
    distanceRep->SetArrowsVisible(true);
    distanceRep->SetTextHPosition(DimensionGeometry::TextHPosition::hpos_Center);
    distanceRep->SetExtensionLineHeight(0.0);
    distanceRep->SetFontSize(24);

    GraphicsView* graphicsView = pSceneWidget->graphicsView();
    SceneSegment* pTopSegment = graphicsView->GetSceneContent()->GetRootSegment();
    m_distanceSegment = new SceneSegment(distanceRep, pTopSegment);
    m_distanceSegment->SetVisible(false);

    Object::Connect(pSceneWidget->selectManager().get(), &SelectionManager::signalItemSelectModified,
                    this, &PrDistanceMeasure::slotItemSelectModified);
    Object::Connect(this, &PrBase::signalReadyChanged,
                    GetSceneWidget(), &CDetectorSceneWidget::slotUpdateCommands);
    GetSceneWidget()->selectManager()->SetSelectionMode(SelectionManager::MultiSelection);
    UpdateSelectedGeoms();
    bRuning = true;
}

//----------------------------------------------------------------------------------------
//
// ---
PrDistanceMeasure::~PrDistanceMeasure()
{
    GetSceneWidget()->selectManager()->ResetSelect();
    VSN_DELETE_AND_NULL(m_distanceSegment);
}

//----------------------------------------------------------------------------------------
//
// ---
void PrDistanceMeasure::slotItemSelectModified()
{
    UpdateSelectedGeoms();
}

//----------------------------------------------------------------------------------------
//
// ---
bool PrDistanceMeasure::InitMeasuredGeoms()
{
    if (IsReady())
    {
        // Register in the collision detector the components between which the distance will be measured.
        m_from = GetCollisionDetector().QueryItem(m_selectedGeoms[0]);
        m_to = GetCollisionDetector().QueryItem(m_selectedGeoms[1]);
    }
    return m_from.modelItem != nullptr && m_to.modelItem != nullptr;
}

//----------------------------------------------------------------------------------------
// // Update information about selected objects from select manager.
// ---
void PrDistanceMeasure::UpdateSelectedGeoms()
{
    m_selectedGeoms.clear();
    for (auto&& item : GetSceneWidget()->selectManager()->GetSelectionItems())
    {
        if (auto* selectedItem = dynamic_cast<InstSelectionItem*>(item))
        {
            MbPath path = selectedItem->GetMathPath();
            path.RemoveInd(0);
            m_selectedGeoms.emplace_back(path);
        }
    }
    SetReady(m_selectedGeoms.size() == 2);
}

//----------------------------------------------------------------------------------------
//
// ---
void PrDistanceMeasure::CreateObject()
{
    PrBase::CreateObject();
    if (InitMeasuredGeoms())
        Evaluate();
}

//----------------------------------------------------------------------------------------
//
// ---
void PrDistanceMeasure::CancelObject()
{
    PrBase::CancelObject();
    m_from = {nullptr, {}, CDET_NULL};
    m_to = {nullptr, {}, CDET_NULL};
    m_selectedGeoms.clear();
}

//----------------------------------------------------------------------------------------
// Calculate the plane in which the dimension annotation will be drawn.
// ---
MbPlane PrDistanceMeasure::DimensionPlane(const CdProximityParameters& distPars) const
{
    MbVector3D v(distPars.fstPnt, distPars.sndPnt);
    GraphicsView* graphicsView = GetSceneWidget()->graphicsView();
    Camera* pCamera = graphicsView->GetViewport()->GetCamera();
    MbVector3D vv = v | pCamera->GetForward();
    return {distPars.fstPnt, v, vv};
}

//---------------------------------------------------------------------------------------
// Measure the distance between two components.
// ---
void PrDistanceMeasure::Evaluate()
{
    CdProximityParameters distPars;
    auto& collisionDetector = GetCollisionDetector();
    collisionDetector.MeasureDistance(m_from, m_to, distPars);
    DimensionRep()->SetMeasuredGeometry(distPars.fstPnt, distPars.sndPnt, DimensionPlane(distPars));
    m_distanceSegment->SetVisible(distPars.theDistance > 1.);
    emit GetSceneWidget()->graphicsView()->GetViewport()->RefreshScreen();
}

//----------------------------------------------------------------------------------------
//
// ---
LinearDimensionRep* PrDistanceMeasure::DimensionRep()
{
    return static_cast<LinearDimensionRep*>(m_distanceSegment->GetRepresentation());
}
