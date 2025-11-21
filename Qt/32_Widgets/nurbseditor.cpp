#include "nurbseditor.h"
#include "utils.h"

#include <mesh.h>
#include <space_instance.h>
#include <cur_line_segment3d.h>
#include <cur_nurbs3d.h>
#include <cur_polyline3d.h>

#include <vsn_pen.h>
#include <vsn_widgets.h>
#include <vsn_scenecontent.h>
#include <vsn_mathrepresentation.h>
#include <vsn_lineardimensiongeometry.h>

#include <last.h>

using namespace VSN;

//-----------------------------------------------------------------------------
//
// ---
NurbsEditor::NurbsEditor( GraphicsScene * pScene )
    : m_pScene(pScene)
{  
    /// base point of nurbs
    m_points.Add({ 80, -43, 35 });
    m_points.Add({ 42, -48, 86 });
    m_points.Add({ 36, -27, 36 });
    m_points.Add({ 18, -49, 25 });

    /// root scenesegment of nurbs
    m_root = new SceneSegment(pScene->GetSceneContent()->GetRootSegment());
    /// build geometry
    Build();
    /// add point widgets
    for(uint32_t i = 0; i < m_points.size(); ++ i)
        AddPointWidget(i, m_points[i]);
    /// add trimming widget
    UpdateTrimmingWidget();
}

//-----------------------------------------------------------------------------
//
// ---
NurbsEditor::~NurbsEditor()
{
}

//-----------------------------------------------------------------------------
//  build geometry
// ---
void NurbsEditor::Build()
{
    /// create source curve
    if (!m_sourceCurve)
    {
        m_sourceCurve = MbNurbs3D::Create(3, m_points, false, nullptr);
        m_trimValue = (m_sourceCurve->GetTMax() + m_sourceCurve->GetTMin())*0.5; // center of curve
    }

    /// update curve by points
    if( m_sourceCurve->Init(3, m_points, false) )
    {
        auto buildCurve = [](MathRepresentation * rep, const SPtr<MbCurve3D> & curve) {
            if (curve == nullptr) return;
            SPtr<MbSpaceInstance> inst(new MbSpaceInstance(*curve));
            SPtr<MbMesh> pMesh(new MbMesh());
            inst->CalculateMesh(MbStepData(ist_SpaceStep, 0.02), MbFormNote(), *pMesh);
            rep->SetMathItem(pMesh);
        };

        /// curve with solid style
        if (!m_nurbs_1)
        {
            m_nurbs_1 = new MathRepresentation();
            m_nurbs_1->GetGeomAt(0)->SetPen(Pen(Color(50, 200, 60), 2.0f));
            m_nurbs_1->SetBuildType(CommandType::Synchronous);
            new SceneSegment(m_nurbs_1, m_root);
        }

        /// curve with dashed style
        if (!m_nurbs_2)
        {
            m_nurbs_2 = new MathRepresentation();
            m_nurbs_2->GetGeomAt(0)->SetPen(Pen(1.0f, PenStyle::dashed, Color(10, 140, 200)));
            m_nurbs_2->SetBuildType(CommandType::Synchronous);
            new SceneSegment(m_nurbs_2, m_root);
        }

        /// update geometry
        buildCurve(m_nurbs_1, SPtr<MbCurve3D>(m_sourceCurve->Trimmed(m_sourceCurve->GetTMin(), m_trimValue, 1)));
        buildCurve(m_nurbs_2, SPtr<MbCurve3D>(m_sourceCurve->Trimmed(m_trimValue, m_sourceCurve->GetTMax(), 1)));
        
        /// update polyline
        SPtr<MbPolyline3D> polyLine(new MbPolyline3D(m_points, false));
        {
            SPtr<MbSpaceInstance> inst(new MbSpaceInstance(*polyLine));
            SPtr<MbMesh> pMesh(new MbMesh());

            inst->CalculateMesh(MbStepData(ist_SpaceStep, 0.02), MbFormNote(), *pMesh);

            if (!m_polyline)
            {
                m_polyline = new MathRepresentation();
                m_polyline->GetGeomAt(0)->SetPen(Pen(1.0f, PenStyle::dashed));
                m_polyline->SetBuildType(CommandType::Synchronous);
                (new SceneSegment(m_polyline, m_root))->SetRenderLayer(2);
            }
            m_polyline->SetMathItem(pMesh);
        }
    }
}

//-----------------------------------------------------------------------------
// add point widget to move points of burbs
// ---
void NurbsEditor::AddPointWidget(uint32_t index, MbCartPoint3D position)
{
   auto widget = new SceneWidget(m_pScene, DefaultModles::baseModel, position);
   widget->SetCustomKey(NodeKey(index));
   widget->SetState(1);

   std::unique_ptr<TouchWidgetProcess> process(new TouchWidgetProcess(widget));
   process->SetWorkProcess(DefaultProcesses::spaceMove.get());
   Object::Connect(process.get(), &TouchWidgetProcess::OnClick, this, &NurbsEditor::slotActivate);

   // set moving process to element with id equal 0
   widget->AssignProcess(DefaultItems::Origin, process.release());

   //widget->AssignProcess(DefaultItems::AxisX, DefaultProcesses::xlocalMove.get());
   //widget->AssignProcess(DefaultItems::AxisY, DefaultProcesses::ylocalMove.get());
   //widget->AssignProcess(DefaultItems::AxisZ, DefaultProcesses::zlocalMove.get());

   std::unique_ptr<TouchWidgetProcess> process_x(new TouchWidgetProcess(widget));
   process_x->SetWorkProcess(DefaultProcesses::xlocalMove.get());

   std::unique_ptr<TouchWidgetProcess> process_y(new TouchWidgetProcess(widget));
   process_y->SetWorkProcess(DefaultProcesses::ylocalMove.get());

   std::unique_ptr<TouchWidgetProcess> process_z(new TouchWidgetProcess(widget));
   process_z->SetWorkProcess(DefaultProcesses::zlocalMove.get());

   Object::Connect(process_x.get(), &TouchWidgetProcess::OnStartWork, this, [widget,this]() {NurbsEditor::slotStartMove(widget,1); });
   Object::Connect(process_x.get(), &TouchWidgetProcess::OnStopWork, this, &NurbsEditor::slotStopMove);
   Object::Connect(process_y.get(), &TouchWidgetProcess::OnStartWork, this, [widget, this]() {NurbsEditor::slotStartMove(widget, 2); });
   Object::Connect(process_y.get(), &TouchWidgetProcess::OnStopWork, this, &NurbsEditor::slotStopMove);
   Object::Connect(process_z.get(), &TouchWidgetProcess::OnStartWork, this, [widget, this]() {NurbsEditor::slotStartMove(widget, 3); });
   Object::Connect(process_z.get(), &TouchWidgetProcess::OnStopWork, this, &NurbsEditor::slotStopMove);
   widget->AssignProcess(DefaultItems::wRight, process_x.release());
   widget->AssignProcess(DefaultItems::wTop, process_y.release());
   widget->AssignProcess(DefaultItems::wFront, process_z.release());

   m_widgets.push_back(widget);
   /// connect modify signal with editor
   Object::Connect(widget, &SceneWidget::OnModified, this, &NurbsEditor::slotModify);
}

//-----------------------------------------------------------------------------
//  update position of the trimming widget
// ---
void NurbsEditor::UpdateTrimmingWidget()
{
    MbCartPoint3D position;
    m_sourceCurve->PointOn(m_trimValue, position);

    if( !m_trimmingWidget )
    {
        // create trimming widget
        m_trimProcess = createCurveMoveProcess(m_sourceCurve, false);
        m_trimmingWidget = new SceneWidget(m_pScene, DefaultModles::positionModel, MbCartPoint3D());
        m_trimmingWidget->AssignProcess(0, m_trimProcess.get());

        Object::Connect(m_trimmingWidget, &SceneWidget::OnModified, this, &NurbsEditor::slotTrimming);
    }

    m_trimmingWidget->Init(position);
}

//-----------------------------------------------------------------------------
//  
// ---
void NurbsEditor::slotActivate(WidgetBase * item)
{
    if (m_activeWidget)
        m_activeWidget->SetState(1);

    m_activeWidget = static_cast<SceneWidget*>(item);

    if (m_activeWidget)
        m_activeWidget->SetState(0);
}

//-----------------------------------------------------------------------------
//  widget change event
// ---
void NurbsEditor::slotModify(SceneWidget * item)
{
    auto key = item->GetCustomKey();
    m_points[key.GetKey()] = item->GetOrigin();

    Build();
    UpdateTrimmingWidget();

    if (item->GetState() > 1)
    {
        if (auto pDim = InitDimension(item->GetOrigin()))
        {
            pDim->SetMeasuredGeometry(m_startPosition, item->GetOrigin(), m_dimPlacement);
        }
    }
    
}

//-----------------------------------------------------------------------------
//  widget change event
// ---
void NurbsEditor::slotTrimming(SceneWidget * item)
{
    MbCartPoint3D point = item->GetOrigin();
    
    if (m_sourceCurve->NearPointProjection(point, m_trimValue, true))
        Build();
}

void NurbsEditor::Hide()
{
    for (auto w : m_widgets)
        w->SetVisible(false);

    m_root->SetVisible(false);
    m_trimmingWidget->SetVisible(false);
}

void NurbsEditor::Show()
{
    for (auto w : m_widgets)
        w->SetVisible(true);

    m_root->SetVisible(true);
    m_trimmingWidget->SetVisible(true);
}


LinearDimensionRep * NurbsEditor::InitDimension(const MbCartPoint3D & pos)
{
    auto pViewport = m_pScene->GetViewport();
    if (pViewport && !m_pDimensionSegment && m_startPosition.DistanceToPoint2(pos) > 1.0)
    {
        m_pDimension = new LinearDimensionRep();
        m_pDimension->SetDimensionColor(Color(255, 215, 0));
        m_pDimension->SetTextHPosition(DimensionGeometry::TextHPosition::hpos_Center);

        static_cast<LinearDimensionGeometry*>(m_pDimension->GetGeomAt(0))->SetExtensionLineHeight(0.0/*10.0/pViewport->GetScale()*/);
        m_pDimensionSegment = new SceneSegment(m_pDimension, m_root);

        Point3DF p1(0,0,0), p2(0, 0, 1);
        pViewport->ScreenPointToWorldPoint(p1, p1);
        pViewport->ScreenPointToWorldPoint(p2, p2);
        MbVector3D v1(p1, p2);
        MbVector3D v2(m_startPosition, pos);
        v1.Normalize();
        v2.Normalize();
        m_dimPlacement = MbPlacement3D(v2,v2|v1, m_startPosition);
        //m_dimPlacement = MbPlacement3D();
    }

    return m_pDimension;
}

void NurbsEditor::slotStartMove(WidgetBase* w, int element)
{
   SceneWidget * pSceneWidget = static_cast<SceneWidget*>(w);
    //m_pDimension = SceneGenerator::Instance()->CreateLinearDimension();
    //m_pDimension->SetMeasuredGeometry()
    //m_pDimensionSegment = new SceneSegment(m_pDimension, m_root);
    //if (pSceneWidget->GetState() != 1)
    {
        m_startPosition = pSceneWidget->GetOrigin();
        pSceneWidget->SetState(element + 1);
    }
}

void NurbsEditor::slotStopMove(WidgetBase* w)
{
    SceneWidget * pScene = static_cast<SceneWidget*>(w);
    delete m_pDimensionSegment;
    m_pDimensionSegment = nullptr;
    m_pDimension = nullptr;

    if (pScene->GetState() != 1)
        pScene->SetState(1);
}