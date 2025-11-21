#include "pickingprimitive.h"
#include <QFile>
#include <cur_contour3d.h>
#include <vsn_geometryrep.h>
#include <vsn_pointgeometry.h>
#include <cur_line_segment3d.h>
#include <last.h>

/* PickingPrimitive */
PickingPrimitive::PickingPrimitive()
    : m_model(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_currentSegmentId(NodeKey::ZERO)
    , m_currenyindexBody(-1)
    , m_currentPrimitiveId(0)
{
    QFile file(":/res/pickingprimitive.c3d");
    if (file.open(QFile::ReadOnly))
    {
        QByteArray byte = file.readAll();
        membuf mem; mem.fromMemory(byte.constData());
        reader::reader_ptr r = reader::CreateMemReader(mem, io::in);
        if (r->good())
        {
            m_model = new MbModel;
            if (!::ReadModelItems(*r, *m_model))
                m_model.reset();
        }
    }

    if (m_model != nullptr)
    {
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
        m_pSceneGenerator->CreateSceneSegment(m_model, pTopSegment);
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &PickingPrimitive::slotFinishBuildRep);
        m_pSceneGenerator->StartBuildGeometry();
    }
    QtVision::createProcessesCameraControls(graphicsEngine());
}

PickingPrimitive::~PickingPrimitive()
{
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

bool PickingPrimitive::isValid() const
{
    return m_model != nullptr;
}

void PickingPrimitive::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(-0.10, 0.0, 500.0));
    ObjectPickSelection* pickSelection = objectPickSelection();
    pickSelection->SetHoverEnabled(true);
//    pickSelection->SetBodyPickEnabled(true);
//    pickSelection->SetEdgePickEnabled(true);
    Object::Connect(pickSelection, &ObjectPickSelection::ObjectHoverMove, this, &PickingPrimitive::slotObjectHoverMove);
}

void PickingPrimitive::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}

void PickingPrimitive::slotObjectHoverMove(PickSelectionEventPtr event)
{
    if (RenderObject* pObject3D = sceneContent()->GetContainer()->GetObjectById(m_currentSegmentId))
    {
        if ((m_currenyindexBody != event->GetGeometryIdx() || m_currentPrimitiveId != event->GetPrimitiveId()) &&
            (m_currenyindexBody != -1 && m_currentPrimitiveId != 0))
        {
            pObject3D->GetRenderState()->Clear();
            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::NormalRenderState);
        }
        else if (m_currentSegmentId != event->GetEssenceKey())
        {
            pObject3D->GetRenderState()->Clear();
            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::NormalRenderState);
        }
    }

    m_currentSegmentId = NodeKey::ZERO;
    m_currenyindexBody = -1;
    m_currentPrimitiveId = 0;

    if (RenderObject* pObject3D = sceneContent()->GetContainer()->GetObjectById(event->GetEssenceKey()))
    {
        m_currentSegmentId = event->GetEssenceKey();
        m_currenyindexBody = event->GetGeometryIdx();
        m_currentPrimitiveId = event->GetPrimitiveId();
#if 1 // 0 - choose only bodies
        if (m_currenyindexBody != -1 && m_currentPrimitiveId != 0)
        {
            pObject3D->GetRenderState()->AddSpecialMaterial(m_currentPrimitiveId, new Material(Color(255, 255, 0)), m_currenyindexBody);
            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::SpecialMaterialPrimitiveState);
        }
        else
#endif
        {
            pObject3D->GetRenderState()->SetSpecialMaterial(new Material(Color(255, 255, 0)));
            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::SpecialMaterialState);
//            pObject3D->GetRenderState()->SetRenderingSpecialState(VSN::SpecialMaterialTransparencyState);
//            pObject3D->GetRenderState()->SetSpecialMaterialTransparency(0.7);
        }
    }
    
    emit setNodeKey(m_currentSegmentId.ToString().c_str());
    emit setBodyIdx(QString::number(m_currenyindexBody));
    emit setPrimId(QString::number(m_currentPrimitiveId));

    emit setMathPathIds(QString::number(event->GetMathPath().Hash()));
    emit setMathPrimId(QString::number(event->GetMathPrimitive()));

    QString strText("None");
    switch(event->GetTypeObject())
    {
        case ObjectType::Vertex: strText = QString("Vertex"); break;
        case ObjectType::Edge: strText   = QString("Edge"); break;
        case ObjectType::Face: strText   = QString("Face"); break;
    }
    emit setTypePrim(strText);
    update();
}

