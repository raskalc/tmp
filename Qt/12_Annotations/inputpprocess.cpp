#include "inputpprocess.h"
#include <model.h>
#include <solid.h>
#include <vsn_geometryfactory.h>
#include <mb_cart_point3d.h>
#include <cur_line3d.h>
#include <vsn_lineardimensiongeometry.h>
#include <last.h>

#define HEIGHTDIM  60
///////////////////////////////////////////////////////////////////////////////
//
// InputProcessBase базовый класс 
//
///////////////////////////////////////////////////////////////////////////////
InputProcessBase::InputProcessBase(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager, GraphicsView* pGraphicsView, Node* pParent)
    : Essence( pParent)
    , m_pSelectManager(nullptr)
    , m_pSegment(nullptr)
    , m_bConstract(false)
{
    m_mode = ModeMeasure::mm_None;
    m_ptrModel = ptrModel;
    m_pGraphicsView = pGraphicsView;
    m_pSelectManager = pSelectManager;
    Object::Connect(m_pSelectManager, &SelectionManager::signalItemSelectModified, this, &InputProcessBase::slotItemSelectModified);
    m_pSelectManager->SetBodySelectionEnabled(false);
}

//-----------------------------------------------------------------------------
//
// ---
InputProcessBase::~InputProcessBase()
{
    if (!m_bConstract && m_pSegment)
    {
        SceneSegment* pTopSegment = m_pGraphicsView->GetSceneContent()->GetRootSegment();
        pTopSegment->RemoveSegment(m_pSegment);
        VSN_DELETE_AND_NULL(m_pSegment)
    }
    m_pSelectManager->UnselectAll();
    emit  m_pGraphicsView->GetViewport()->RefreshScreen();
    Object::Disconnect(m_pSelectManager, &SelectionManager::signalItemSelectModified, this, &InputProcessBase::slotItemSelectModified);
}

//-----------------------------------------------------------------------------
//
// ---
void InputProcessBase::mousePressEvent(QMouseEvent*)
{

}
//-----------------------------------------------------------------------------
//
// ---
void InputProcessBase::mouseMoveEvent(QMouseEvent*)
{

}

//-----------------------------------------------------------------------------
//
// ---
MbCartPoint3D InputProcessBase::mapPointOnPlane(int x, int y, const MbCartPoint3D pntOrg)
{
    Viewport* pViewPort = m_pGraphicsView->GetViewport().get();
    MbCartPoint3D retPnt;
    Point3DF worldPoint;
    MbCartPoint logPos(x, y);
    pViewPort->ConvertScreenPointToParallelScreenPlane(logPos, pntOrg, worldPoint);
    return worldPoint;
}

void InputProcessBase::ItemSelectVertex(MbSolid* , uint32 )
{

}
void InputProcessBase::ItemSelectEdge(SPtr<MbSolid> , uint32 )
{

}
void InputProcessBase::ItemSelectFace(SPtr<MbSolid> , uint32 )
{

}


//-----------------------------------------------------------------------------
//
// ---
void InputProcessBase::slotItemSelectModified()
{
    auto lstItem = m_pSelectManager->GetSelectionItems();
    if (lstItem.size() == 0) return;
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(*it);
        if (!item) return;
        MbPath path = item->GetMathPath();
        MbMatrix3D matrx;
        const MbItem* pMathItem = m_ptrModel->GetItemByPath(path, matrx);
        if (!pMathItem) return;
        matrx = item->GetSceneSegment()->GetAbsoluteMatrix();
        const MbSolid* pSolid = static_cast<const MbSolid*>(pMathItem);
        if (!pSolid)  return;
        SPtr<MbSolid> pSolidCopy(&(MbSolid&)pSolid->Duplicate());
        pSolidCopy->Transform(matrx);
        uint32 id = item->GetMathPrimitive();
        if (id == c3d::UNDEFINED_SNAME) return;
        switch (item->GetType())
        {
        case ObjectType::Face:
            ItemSelectFace(pSolidCopy, id);
            break;
        case ObjectType::Edge:
            ItemSelectEdge(pSolidCopy, id);
            break;
        case ObjectType::Vertex:
            ItemSelectVertex(pSolidCopy, id);
            break;
        default:
            break;
        }
    }
}
///////////////////////////////////////////////////////////////////////////////
//
// InputLinearDimension
//
///////////////////////////////////////////////////////////////////////////////
InputLinearDimension::InputLinearDimension(SPtr<MbModel> ptrModel, SelectionManager* ptrSelectManager, GraphicsView* pGraphicsView, Node* pParent)
    : InputProcessBase(ptrModel, ptrSelectManager,pGraphicsView, pParent)
    , m_point1(nullptr)
    , m_point2(nullptr)
{
    SceneSegment* pTopSegment = pGraphicsView->GetSceneContent()->GetRootSegment();
    m_pLinearDimensionRep = GeometryFactory::Instance()->CreateLinearDimension();
    m_pLinearDimensionRep->SetExtensionLineHeight(HEIGHTDIM / pGraphicsView->GetViewport()->GetScale());
    m_pSegment = new SceneSegment(m_pLinearDimensionRep);
    pTopSegment->AddSegment(m_pSegment);
    m_pSelectManager->SetFaceSelectionEnabled(false);
    m_pSelectManager->SetEdgeSelectionEnabled(true);
    m_pSelectManager->SetVertexSelectionEnabled(true);
    m_pSelectManager->SetSelectionMode(SelectionManager::SelectionMode::SingleSelection);
}

//-----------------------------------------------------------------------------
//
// ---
InputLinearDimension::~InputLinearDimension()
{
    VSN_DELETE_AND_NULL(m_point1)
    VSN_DELETE_AND_NULL(m_point2)
}

//-----------------------------------------------------------------------------
//
// ---
void InputLinearDimension::mousePressEvent(QMouseEvent* event)
{

    if (m_point1) return;
    Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
    m_point1 = new MbCartPoint3D(mapPointOnPlane(event->pos().x(), event->pos().y(), pCamera->GetPosition()));
    m_point2 = new MbCartPoint3D(*m_point1);
}

//-----------------------------------------------------------------------------
//
// ---
void InputLinearDimension::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_point1) return;

    if (m_mode == mm_State1)
    {
        Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
        *m_point2 = mapPointOnPlane(event->pos().x(), event->pos().y(),* m_point1);
        MbVector3D v = *m_point2 - *m_point1;
        MbVector3D vv = v | pCamera->GetForward();
        MbPlane pl(*m_point1, v, vv);
        m_pLinearDimensionRep->SetMeasuredGeometry(*m_point1, *m_point2, pl);
    }
    emit  m_pGraphicsView->GetViewport()->RefreshScreen();
}

//-----------------------------------------------------------------------------
//
// ---
void InputLinearDimension::ItemSelectVertex(MbSolid* pSolid, uint32 nMathPrimitive)
{
    RPArray<MbVertex> vertexes;
    pSolid->GetVertices(vertexes);
    Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
    for (MbVertex* curItem : vertexes)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        switch (m_mode)
        {
        case ModeMeasure::mm_None:
            *m_point1 = curItem->GetCartPoint();
            m_mode = ModeMeasure::mm_State1;
            break;
        case ModeMeasure::mm_State1:
            *m_point2 = curItem->GetCartPoint();
            MbVector3D v = *m_point2 - *m_point1;
            MbVector3D vv = v | pCamera->GetForward();
            MbPlane pl(*m_point1, v, vv);
            m_pLinearDimensionRep->SetMeasuredGeometry(*m_point1, *m_point2, pl);
            emit m_pGraphicsView->GetViewport()->RefreshScreen();
            m_bConstract = true;
            m_mode = ModeMeasure::mm_End;
            break;
        }
        break;
    }
}

//-----------------------------------------------------------------------------
//
// ---
void InputLinearDimension::ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive)
{
    RPArray<MbCurveEdge> edges;
    ptrSolid->GetEdges(edges);
    for (MbCurveEdge* curItem : edges)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        const   MbCurve3D* curve = curItem->GetSpaceCurve();
        double t1 = curve->GetTMin();
        double t2 = curve->GetTMax();
        if (!m_pLinearDimensionRep) return;
        Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
        if (m_pSelectManager->GetSelectionMode() == SelectionManager::SelectionMode::SingleSelection)
        {
            if (curve->IsStraight())
            {
                *m_point1 = curve->PointOn(t1);
                *m_point2 = curve->PointOn(t2);
                MbVector3D v = *m_point2 - *m_point1;
                MbVector3D vv = v | pCamera->GetForward();
                MbPlane pl(*m_point1, v, vv);
                m_pLinearDimensionRep->SetMeasuredGeometry(*m_point1, *m_point2, pl);
                emit m_pGraphicsView->GetViewport()->RefreshScreen();
                m_bConstract = true;
                m_mode = ModeMeasure::mm_End;
            }
        }
        else
        {
            if (m_mode == mm_None)
            {
                t1 = (t1 + t2) / 2;
                *m_point1 = curve->PointOn(t1);
                m_mode = mm_State1;
            }
            else if (m_mode == mm_State1)
            {
                t1 = (t1 + t2) / 2;
                *m_point2 = curve->PointOn(t1);
                MbVector3D v = *m_point2 - *m_point1;
                MbVector3D vv = v | pCamera->GetForward();
                MbPlane pl(*m_point1, v, vv);
                m_pLinearDimensionRep->SetMeasuredGeometry(*m_point1, *m_point2, pl);
                emit m_pGraphicsView->GetViewport()->RefreshScreen();
                m_bConstract = true;
                m_mode = ModeMeasure::mm_End;
            }
        }
        break;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
// InputLinearDimension класс для всех InputAngleDimensions
//
///////////////////////////////////////////////////////////////////////////////
InputAngleDimensions::InputAngleDimensions(SPtr<MbModel> ptrModel, SelectionManager* ptrSelectManager, GraphicsView* pGraphicsView, Node* pParent)
    : InputProcessBase(ptrModel, ptrSelectManager, pGraphicsView, pParent)
    , m_pEdgeStart(nullptr)
{
    SceneSegment* pTopSegment = pGraphicsView->GetSceneContent()->GetRootSegment();
    m_pAngelDimensionRep = GeometryFactory::Instance()->CreateAngleDimension();
    m_pSegment = new SceneSegment(m_pAngelDimensionRep);
    pTopSegment->AddSegment(m_pSegment);
    m_pSelectManager->SetFaceSelectionEnabled(false);
    m_pSelectManager->SetEdgeSelectionEnabled(true);
    m_pSelectManager->SetVertexSelectionEnabled(false);
    m_pSelectManager->SetSelectionMode(SelectionManager::SelectionMode::MultiSelection);
}

//-----------------------------------------------------------------------------
//
// ---
InputAngleDimensions::~InputAngleDimensions()
{
    VSN_DELETE_AND_NULL(m_pEdgeStart)
}

//-----------------------------------------------------------------------------
//
// ---
void InputAngleDimensions::ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive)
{
    RPArray<MbCurveEdge> edges;
    ptrSolid->GetEdges(edges);
    if (m_pSelectManager->GetSelectionMode() == SelectionManager::SelectionMode::SingleSelection) return;
    for (MbCurveEdge* curItem : edges)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        if (m_mode == mm_None)
        {
            m_pEdgeStart = curItem->DataDuplicate();
            m_mode = mm_State1;
        }
        else if (m_mode == mm_State1)
        {
            const MbCurve3D* curv1 = m_pEdgeStart->GetSpaceCurve();
            const MbCurve3D* curv2 = curItem->GetSpaceCurve();
            if (!curv1->IsStraight() || !curv2->IsStraight())
            {
                return;
            }
            double t1, t2;
            curv1->DistanceToCurve(*curv2, t1, t2);
            MbCartPoint3D Center = curv1->PointOn(t1);
            t1 = (curv1->GetTMax() + curv1->GetTMin()) / 2;
            t2 = (curv2->GetTMax() + curv2->GetTMin()) / 2;
            MbCartPoint3D pnt1 = curv1->PointOn(t1);
            MbCartPoint3D pnt2 = curv2->PointOn(t2);
            m_pAngelDimensionRep->SetMeasuredGeometry(Center, pnt1, pnt2);
            emit m_pGraphicsView->GetViewport()->RefreshScreen();
            m_bConstract = true;
            m_mode = ModeMeasure::mm_End;
        }
        break;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
// InputAngleDimensions
//
///////////////////////////////////////////////////////////////////////////////
InputRadialDimension::InputRadialDimension(SPtr<MbModel> ptrModel, SelectionManager* ptrSelectManager, GraphicsView* pGraphicsView, Node* pParent)
    : InputProcessBase(ptrModel, ptrSelectManager, pGraphicsView, pParent)
{
    SceneSegment* pTopSegment = pGraphicsView->GetSceneContent()->GetRootSegment();
    m_pRadialDimensionRep = GeometryFactory::Instance()->CreateRadialDimension();
    m_pSegment = new SceneSegment(m_pRadialDimensionRep);
    pTopSegment->AddSegment(m_pSegment);
    m_pSelectManager->SetFaceSelectionEnabled(false);
    m_pSelectManager->SetEdgeSelectionEnabled(true);
    m_pSelectManager->SetVertexSelectionEnabled(false);
    m_pSelectManager->SetSelectionMode(SelectionManager::SelectionMode::SingleSelection);
}

//-----------------------------------------------------------------------------
//
// ---
InputRadialDimension::~InputRadialDimension()
{

}

//-----------------------------------------------------------------------------
//
// ---
void InputRadialDimension::ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive)
{
    RPArray<MbCurveEdge> edges;
    ptrSolid->GetEdges(edges);
    for (MbCurveEdge* curItem : edges)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        const   MbCurve3D* curve = curItem->GetSpaceCurve();
        MbeSpaceType eType = curve->IsA();
        if (eType == MbeSpaceType::st_ReparamCurve3D)
        {
            curve = &(curve->GetBasisCurve());
            eType = curve->IsA();
        }
        if (eType == MbeSpaceType::st_Arc3D)
        {
            MbArc3D* pArc = (MbArc3D*)curve;
            m_pRadialDimensionRep->SetMeasuredGeometry(*pArc);
            emit m_pGraphicsView->GetViewport()->RefreshScreen();
            m_bConstract = true;
            m_mode = ModeMeasure::mm_End;
        }
        break;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
// InputDiameterDimension
//
///////////////////////////////////////////////////////////////////////////////
InputDiameterDimension::InputDiameterDimension(SPtr<MbModel> ptrModel, SelectionManager* ptrSelectManager, GraphicsView* pGraphicsView, Node* pParent)
    : InputProcessBase(ptrModel, ptrSelectManager, pGraphicsView, pParent)
{
    SceneSegment* pTopSegment = pGraphicsView->GetSceneContent()->GetRootSegment();
    m_pDiameterDimensionRep = GeometryFactory::Instance()->CreateDiameterDimension();
    m_pSegment = new SceneSegment(m_pDiameterDimensionRep);
    pTopSegment->AddSegment(m_pSegment);
    m_pSelectManager->SetFaceSelectionEnabled(false);
    m_pSelectManager->SetEdgeSelectionEnabled(true);
    m_pSelectManager->SetVertexSelectionEnabled(false);
    m_pSelectManager->SetSelectionMode(SelectionManager::SelectionMode::SingleSelection);
}

//-----------------------------------------------------------------------------
//
// ---
InputDiameterDimension::~InputDiameterDimension()
{
    Object::Disconnect(m_pSelectManager, &SelectionManager::signalItemSelectModified, this, &InputLinearDimension::slotItemSelectModified);
}

//-----------------------------------------------------------------------------
//
// ---
void InputDiameterDimension::ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive)
{
    RPArray<MbCurveEdge> edges;
    ptrSolid->GetEdges(edges);
    for (MbCurveEdge* curItem : edges)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        const   MbCurve3D* curve2 = curItem->GetSpaceCurve();
        MbeSpaceType eType = curve2->IsA();
        if (eType == MbeSpaceType::st_ReparamCurve3D)
        {
            curve2 = &(curve2->GetBasisCurve());
            eType = curve2->IsA();
        }
        if (eType == MbeSpaceType::st_Arc3D)
        {
            MbArc3D* pArc = (MbArc3D*)curve2;
            m_pDiameterDimensionRep->SetMeasuredGeometry(*pArc);
            emit m_pGraphicsView->GetViewport()->RefreshScreen();
            m_bConstract = true;
            m_mode = ModeMeasure::mm_End;
        }
        break;
    }
}
///////////////////////////////////////////////////////////////////////////////
//
// InputComment
//
///////////////////////////////////////////////////////////////////////////////
InputComment::InputComment(SPtr<MbModel> ptrModel, SelectionManager* ptrSelectManager, GraphicsView* pGraphicsView, Node* pParent)
    : InputProcessBase(ptrModel, ptrSelectManager, pGraphicsView, pParent)
    , m_point1(nullptr)
    , m_point2(nullptr)
{
    SceneSegment* pTopSegment = pGraphicsView->GetSceneContent()->GetRootSegment();
    m_pCommentRep = GeometryFactory::Instance()->CreateComment(L"Text");
    m_pSegment = new SceneSegment(m_pCommentRep);
    pTopSegment->AddSegment(m_pSegment);
    m_pSelectManager->SetFaceSelectionEnabled(true);
    m_pSelectManager->SetEdgeSelectionEnabled(true);
    m_pSelectManager->SetVertexSelectionEnabled(true);
    m_pSelectManager->SetSelectionMode(SelectionManager::SelectionMode::SingleSelection);
}

//-----------------------------------------------------------------------------
//
// ---
InputComment::~InputComment()
{
    VSN_DELETE_AND_NULL(m_point1)
    VSN_DELETE_AND_NULL(m_point2)
    m_pSelectManager->SetDynamicHighlighting(true);
}
//-----------------------------------------------------------------------------
//
// ---
void InputComment::mousePressEvent(QMouseEvent* event)
{
    if (m_point1)
    {
        m_bConstract = true;
        m_mode = mm_End;
        return;
    }
    Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
    m_point1 = new MbCartPoint3D(mapPointOnPlane(event->pos().x(), event->pos().y(), pCamera->GetPosition()));
    m_point2 = new MbCartPoint3D(*m_point1);
}

//-----------------------------------------------------------------------------
//
// ---
void InputComment::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_point1) return;
    Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
    *m_point2 = MbCartPoint3D(mapPointOnPlane(event->pos().x(), event->pos().y(), pCamera->GetPosition()));
    m_pCommentRep->Init(*m_point1, *m_point2);
    emit m_pGraphicsView->GetViewport()->RefreshScreen();
}
//-----------------------------------------------------------------------------
//
// ---
void InputComment::ItemSelectVertex(MbSolid* pSolid, uint32 nMathPrimitive)
{
    RPArray<MbVertex> vertexes;
    pSolid->GetVertices(vertexes);
    for (MbVertex* curItem : vertexes)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        switch (m_mode)
        {
        case ModeMeasure::mm_None:
            *m_point1 = curItem->GetCartPoint();
            m_pSelectManager->SetDynamicHighlighting(false);
            break;
        }
        break;
    }
}
//-----------------------------------------------------------------------------
//
// ---
void InputComment::ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive)
{
    RPArray<MbCurveEdge> edges;
    ptrSolid->GetEdges(edges);
    for (MbCurveEdge* curItem : edges)
    {
        if (curItem->GetName().Hash() != nMathPrimitive) continue;
        Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
        MbLine3D curve1 = {*m_point1, pCamera->GetForward()};
        const   MbCurve3D* curve2 = curItem->GetSpaceCurve();
        double t1 = 0, t2 = 0;
        curve2->DistanceToCurve(curve1, t1, t2);
        MbCartPoint3D pntTmp1 = curve2->PointOn(t1);
        if (curve2->IsClosed())
        {
            double fdis1 = pntTmp1.DistanceToPoint(*m_point1);
            SPtr<MbCurve3D> pCurvTrim(curve2->Trimmed(curve2->GetTMin(), curve2->GetTMax(), -1));
            pCurvTrim->DistanceToCurve(curve1, t1, t2);
            MbCartPoint3D pntTmp2 = pCurvTrim->PointOn(t1);
            double fdis2 = pntTmp2.DistanceToPoint(*m_point1);
            if (IsMore(fdis1, fdis2))
                *m_point1 = pntTmp2;
            else
                *m_point1 = pntTmp1;
            m_pSelectManager->SetDynamicHighlighting(false);
        }
        break;
    }
}
//-----------------------------------------------------------------------------
//
// ---
void InputComment::ItemSelectFace(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive)
{
   double fDelta = (double)m_pGraphicsView->GetSceneEngine()->GetObjectPickSelection()->GetSelectionSquareSize();
   RPArray<MbFace> faces;
   ptrSolid->GetFaces(faces);
   for (MbFace* curItem : faces)
   {
       if (curItem->GetName().Hash() != nMathPrimitive) continue;
       Camera* pCamera = m_pGraphicsView->GetViewport()->GetCamera();
       const MbSurface& surf = curItem->GetSurface();
       double t, u, v;
       MbVector3D vDir = pCamera->GetForward();
       MbLine3D curve1 = {*m_point1, vDir};
       double fLength = surf.DistanceToCurve(curve1, u, v, t);
       if (fLength < fDelta)
           surf.PointOn(u, v, *m_point1);
       m_pSelectManager->SetDynamicHighlighting(false);
       break;
   }
}
