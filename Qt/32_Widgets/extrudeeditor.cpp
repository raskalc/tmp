#include "vsn_pen.h"
#include "extrudeeditor.h"
#include "utils.h"

#include <vsn_widgets.h>
#include <vsn_scenecontent.h>
#include <vsn_transform.h>

#include <cur_polyline.h>
#include <cur_polyline3d.h>
#include <cur_contour.h>
#include <cur_nurbs3d.h>
#include <mb_nurbs_function.h>
#include <mesh.h>
#include <surface.h>
#include <action_solid.h>

#include <last.h>

using namespace VSN;
using namespace Features;

//-----------------------------------------------------------------------------
//  
// ---
ExtrudeEditor::ExtrudeEditor( GraphicsScene * pScene )
    : m_pScene(pScene)
{  
    /// points of the sketch
    m_points = std::vector<MbCartPoint>{
        { 30,  0 },
        { 20,-20 },
        { 0, -30 },
        {-20,-20 },
        {-30,  0 },
        {-20, 20 },
        {   0,30 },
        { 20, 20 },
    };

    m_root = new SceneSegment(pScene->GetSceneContent()->GetRootSegment());

    /// build geometry
    Build();

    /// create extrusion widget with direct model
    m_extrusionWidget = new SceneWidget( m_pScene, DefaultModles::directModel );
    /// assign move process by local axis
    m_extrusionWidget->AssignProcess(0, DefaultProcesses::zlocalMove.get());
    m_extrusionWidget->SetCustomKey(NodeKey(0));

    Object::Connect(m_extrusionWidget, &SceneWidget::OnModified, this, &ExtrudeEditor::slotModify);

    // Create point widgets
    for (size_t id = 0, count = m_points.size(); count > id; ++id)
        AddWidget((uint32_t)id);

    /// update position of the widgets
    CorrectWidgets();
    CorrectSketchPlacement();
    CorrectExtrusionWidget();
}

//-----------------------------------------------------------------------------
//  
// ---
ExtrudeEditor::~ExtrudeEditor()
{
}

//-----------------------------------------------------------------------------
//  
// ---
bool ExtrudeEditor::BuildContour()
{
    if (!m_pContour)
    {
        SPtr<MbPolyline> polyLine(new MbPolyline(m_points, true/*closed*/));
        m_pContour = new MbContour(std::vector<MbCurve*>{ polyLine.get() }, false);

        SPtr<MbPlaneInstance> instance(new MbPlaneInstance(*polyLine,m_placement));
        m_pMathContour->SetMathItem(instance);
    }
    return m_pContour->IsClosed();
}

//-----------------------------------------------------------------------------
//  
// ---
MbSolid * ExtrudeEditor::Extrude()
{
    if(!BuildContour())
        return nullptr;

    RPArray<MbContour> contours;
    contours.Add(m_pContour);
    MbSurface* surface = new MbPlane(m_placement);
    MbSweptData curves = MbSweptData(*surface, contours);
    ExtrusionValues  pExtParams(m_height, 0.0);

    MbSNameMaker* pNameMaker = new MbSNameMaker(10, MbSNameMaker::i_SideNone, 12);
    PArray<MbSNameMaker> nameMakers;
    nameMakers.Add(pNameMaker);

    MbSolid* pResSolid = nullptr;
    ExtrusionSolid(curves, m_placement.Normal(), NULL, NULL, 
        false, pExtParams, *pNameMaker, nameMakers, pResSolid);
    return pResSolid;
}

//-----------------------------------------------------------------------------
//  correct position of widget by center of sketch
// ---
void ExtrudeEditor::CorrectExtrusionWidget()
{
    MbCartPoint center;
    MbRect rect = m_pContour->GetCube();
    rect.GetCenter(center);

    MbCartPoint3D extrudeOrigin(center.x, center.y, m_height);
    m_placement.GetPointFrom(extrudeOrigin);

    MbPlacement3D extrudePlacement(extrudeOrigin, m_placement.Normal());
    m_extrusionWidget->Init(extrudePlacement.GetMatrixFrom());
}

//-----------------------------------------------------------------------------
//  
// ---
void ExtrudeEditor::CorrectWidgets()
{
    for (auto widget : m_contourWidgets)
    {
        int index = widget->GetCustomKey().GetKey() - 1;

        MbCartPoint3D point(m_points[index].x, m_points[index].y, m_height);
        m_placement.GetPointFrom(point);

        MbPlacement3D wPlacement(m_placement);
        wPlacement.SetOrigin(point);
        widget->Init(wPlacement.GetMatrixFrom());
    }
}

//-----------------------------------------------------------------------------
//  
// ---
void ExtrudeEditor::CorrectSketchPlacement()
{
    if( m_sketchPosition )
    {
        MbPlacement3D place(m_placement);
        place.Move(m_placement.Normal()*m_height);
        m_sketchPosition->SetMatrix(place.GetMatrixFrom());
    }
}

//-----------------------------------------------------------------------------
//  
// ---
void ExtrudeEditor::Build()
{
    if (!m_pMathGeom)
    {
        m_pMathGeom = new MathRepresentation();
        m_pMathGeom->SetBuildType(CommandType::Synchronous);
        (new SceneSegment(m_pMathGeom, m_root))->SetRenderLayer(1);
    }

    if (!m_pMathContour)
    {
        m_pMathContour = new MathRepresentation();
        m_pMathContour->SetBuildType(CommandType::Synchronous);
        m_pMathContour->GetGeomAt(0)->SetPen(Pen(Color(50, 200, 60), 2.0f));
        
        auto pMathContourSeg = new SceneSegment(m_pMathContour, m_root);
        pMathContourSeg->SetRenderLayer(2);
        m_sketchPosition = new Transform(pMathContourSeg);
    }

    // update extruded geometry
    if (auto solid = Extrude())
        m_pMathGeom->SetMathItem(solid);
}

//-----------------------------------------------------------------------------
// add point widget to move points of burbs
// ---
void ExtrudeEditor::AddWidget(uint32_t index)
{
    auto widget = new SceneWidget(m_pScene, DefaultModles::rectModel);
    widget->SetCustomKey(NodeKey(index + 1));
    widget->AssignProcess(0, DefaultProcesses::xylocalMove.get());
    m_contourWidgets.push_back(widget);
    Object::Connect(widget, &SceneWidget::OnModified, this, &ExtrudeEditor::slotModify);
}

//-----------------------------------------------------------------------------
//  widget change event
// ---
void ExtrudeEditor::slotModify(SceneWidget* item)
{
    if (m_extrusionWidget->GetCustomKey() == item->GetCustomKey())
    {
        auto key = item->GetCustomKey();
        if (item->GetOrigin().z < 1.0)
            item->Init(MbCartPoint3D(item->GetOrigin().x, item->GetOrigin().y, 1.0));

        m_height = item->GetOrigin().z;

        CorrectSketchPlacement();
        CorrectWidgets();
    }
    else
    {
        int index = static_cast<int>(item->GetCustomKey().GetKey()) - 1;
        if (index > -1 && index < m_points.size())
        {
            MbCartPoint3D point = item->GetOrigin();
            m_placement.PointProjection(point, m_points[index].x, m_points[index].y);
            CorrectExtrusionWidget();
            m_pContour = nullptr;
        }
    }

    Build();
}

//-----------------------------------------------------------------------------
//  
// ---
void ExtrudeEditor::Show()
{
    m_extrusionWidget->SetVisible(true);
    for (auto w : m_contourWidgets)
        w->SetVisible(true);
    m_root->SetVisible(true);
}

//-----------------------------------------------------------------------------
//  
// ---
void ExtrudeEditor::Hide()
{
    m_extrusionWidget->SetVisible(false);
    for (auto w : m_contourWidgets)
        w->SetVisible(false);
    m_root->SetVisible(false);
}