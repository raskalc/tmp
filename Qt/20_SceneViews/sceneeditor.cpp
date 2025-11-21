#include "sceneeditor.h"
#include <cur_line_segment.h>
#include <cur_contour.h>
#include <action_solid.h>
#include <solid.h>
#include <mb_operation_result.h>
#include <reference_item.h>

#include <qt_resstream.h>
#include <vsn_texture2d.h>
#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
SceneEditor::SceneEditor(GraphicsSceneEnginePtr ptrEngine)
    : m_ptrEngine(ptrEngine)
    , m_pEditSolid(new MathRepresentation())
    , m_pSegmentEditSolid(nullptr)
{
    Object::Connect(m_ptrEngine->GetObjectPickSelection(), &ObjectPickSelection::ObjectHoverMove, this, &SceneEditor::slotObjectHoverMove);
    m_ptrEngine->GetObjectPickSelection()->SetHoverEnabled(true);
}

//-----------------------------------------------------------------------------
// 
// ---
SceneEditor::~SceneEditor()
{
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneEditor::initializeScene()
{
    if( m_pContour2D.is_null() )
    {
        m_pContour2D = new MbContour();

        SceneSegment* rootSegment = m_ptrEngine->GetTopSceneSegment();
        m_pEditSolid->SetBuildType(CommandType::Synchronous);
        m_pSegmentEditSolid = new SceneSegment(m_pEditSolid, rootSegment);
        m_pSegmentEditSolid->SetRenderLayer(1, false);

        MbCartPoint p1(0.0, 0.0), p2(300.0, 0.0), p3(300.0, 300.0), p4(-300.0, 300.0), p5(-300.0, -300.0), p6(0.0, -300.0);
        SPtr<MbLineSegment> Seg1(new MbLineSegment(p1, p2));
        SPtr<MbLineSegment> Seg2(new MbLineSegment(p2, p3));
        SPtr<MbLineSegment> Seg3(new MbLineSegment(p3, p4));
        SPtr<MbLineSegment> Seg4(new MbLineSegment(p4, p5));
        SPtr<MbLineSegment> Seg5(new MbLineSegment(p5, p6));
        SPtr<MbLineSegment> Seg6(new MbLineSegment(p6, p1));

        SPtr<MbContour> ptrContour(new MbContour());
        m_pContour2D->AddSegment(Seg1);
        m_pContour2D->AddSegment(Seg2);
        m_pContour2D->AddSegment(Seg3);
        m_pContour2D->AddSegment(Seg4);
        m_pContour2D->AddSegment(Seg5);
        m_pContour2D->AddSegment(Seg6);

        SceneSegment* pTopSegment = m_ptrEngine->GetTopSceneSegment();
        Q_ASSERT(pTopSegment != nullptr);
        SceneSegment* pSegment = new SceneSegment(GeometryFactory::Instance()->CreateRectangle(1024.0, 1024.0), pTopSegment);
        QtVision::QtResStream stream(":/res/dummy.png");
        (*pSegment->GetMaterials().begin())->SetTexture(new Texture2D(stream));
        MbMatrix3D relativeMatrix; relativeMatrix.Rotate(AXIS_0X, -M_PI_2);
        pSegment->GetTransform().SetMatrix(relativeMatrix);
        m_placement.Init(relativeMatrix);
        createExtrusionSolid();
    }
}

//-----------------------------------------------------------------------------
// 
// ---
bool SceneEditor::createExtrusionSolid()
{
    MbSweptData* pCurves = new MbSweptData(m_placement, *m_pContour2D);
    MbVector3D extDir(0.0, 100.0, 0.0);
    ExtrusionValues pExtParams(m_depthValue, 0.0);
    pExtParams.side1.rake = m_angleValue * M_DEGRAD;

    MbSNameMaker * pNameMaker = new MbSNameMaker(10, MbSNameMaker::i_SideNone, 12);
    PArray<MbSNameMaker> nameMakers;
    nameMakers.Add(pNameMaker);
    
    MbSolid * pResSolid = nullptr;
    bool result = ExtrusionSolid(*pCurves, extDir, NULL, NULL, false, 
        pExtParams, *pNameMaker, nameMakers, pResSolid) == rt_Success;
    if (result)
    {
        m_pEditSolid->SetMathItem(static_cast<MbItem*>(pResSolid));
        if (MathGeometry* pGeometry = vobject_cast<MathGeometry*>(m_pEditSolid->GetGeomAt(0)))
        {
            if (pGeometry->GetMaterialCount() > 0)
            {
                std::list<NodeKey> ids = pGeometry->GetMaterialIds();
                auto id = (*ids.begin());
                Material* pMaterial = pGeometry->GetMaterialById(id);
                Q_ASSERT(pMaterial != nullptr);
                pMaterial->SetDiffuse(Color(255, 0, 0));
                pMaterial->SetOpacity(0.5);
                emit updateScene();
            }
        }
    }
    delete pCurves;
    return result;
}

//-----------------------------------------------------------------------------
// 
// ---
bool SceneEditor::depthChanged(double val)
{
    m_depthValue = val;
    createExtrusionSolid();
    return true;
}

//-----------------------------------------------------------------------------
// 
// ---
bool SceneEditor::angleChanged(double val)
{
    double saveAngle = m_angleValue;
    m_angleValue = val;
    if (!createExtrusionSolid())
    {
        m_angleValue = saveAngle;
        emit resetAngle(m_angleValue);
        return false;
    }
    return false;
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneEditor::createOperation()
{
    SceneSegment* pTopSegment = m_ptrEngine->GetTopSceneSegment();
    m_pSegmentEditSolid->SetParent(nullptr);
    // apply default material
    if (MathGeometry* pGeometry = vobject_cast<MathGeometry*>(m_pEditSolid->GetGeomAt(0)))
    {
        if (pGeometry->GetMaterialCount() > 0)
        {
            std::list<NodeKey> ids = pGeometry->GetMaterialIds();
            auto id = (*ids.begin());
            Material* pMaterial = pGeometry->GetMaterialById(id);
            Q_ASSERT(pMaterial != nullptr);
            Material defMaterial;
            pMaterial->CopyFrom(defMaterial);
        }
    }
    // add to visual graph
    m_pSegmentEditSolid->SetRenderLayer(0, false);
    pTopSegment->AddSegment(m_pSegmentEditSolid);
    emit updateScene();
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneEditor::slotObjectHoverMove(PickSelectionEventPtr event)
{
    SelectObjectInfo hoverInfo { event->GetEssenceKey(), event->GetGeometryIdx(), event->GetPrimitiveId() };
    if (hoverInfo != m_hoverInfo && m_hoverInfo != SelectObjectInfo() )
    {
        if (RenderObject* pObject3D = m_ptrEngine->GetSceneContent()->GetContainer()->GetObjectById(m_hoverInfo.m_segmentId))
        {
            pObject3D->GetRenderState()->ClearSpecialMaterials();
            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::NormalRenderState);
        }
    }

    m_hoverInfo = {};

    if (RenderObject* pObject3D = m_ptrEngine->GetSceneContent()->GetContainer()->GetObjectById(hoverInfo.m_segmentId))
    {
        if ( hoverInfo.m_primitiveId != 0 )
        {
            pObject3D->GetRenderState()->ClearSpecialMaterials();
            pObject3D->GetRenderState()->AddSpecialMaterial(hoverInfo.m_primitiveId, new Material(Color(255, 255, 0)), hoverInfo.m_indexBody);
            if (pObject3D->GetRenderState()->GetRenderingState() != VSN::PrimitiveSelectedState)
                pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::SpecialMaterialPrimitiveState);
        }
        else
        {
            pObject3D->GetRenderState()->SetSpecialMaterial(new Material(Color(255, 255, 0)));
            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::SpecialMaterialState);
        }
        m_hoverInfo = hoverInfo;
    }
    emit updateScene();
}

//-----------------------------------------------------------------------------
//
// ---
void SceneEditor::changeRenderMode(RenderMode mode)
{
    if (QtVision::QtOpenGLSceneWidget* pActiveView = qobject_cast<QtVision::QtOpenGLSceneWidget*>(QApplication::focusWidget()))
    {
        pActiveView->graphicsView()->SetRenderMode(mode);
        emit updateScene();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void SceneEditor::changeOrientation(Orientation orientation)
{
    if (QtVision::QtOpenGLSceneWidget* pActiveView = qobject_cast<QtVision::QtOpenGLSceneWidget*>(QApplication::focusWidget()))
    {
        pActiveView->graphicsView()->SetSmoothTransition(true);
        pActiveView->graphicsView()->SetOrientationCamera(orientation, true);
    }
}
