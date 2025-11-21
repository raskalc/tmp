#include "editor.h"

#include <cur_arc.h>
#include <cur_line_segment3d.h>

#include <mb_axis3d.h>
#include <plane_instance.h>

#include <vsn_painter.h>
#include <vsn_brush.h>
#include <vsn_coordlocator.h>
#include <vsn_markergeometry.h>
#include <vsn_planemarker.h>
#include <vsn_geometryrep.h>
#include <vsn_painter.h>
#include <vsn_pen.h>
#include <vsn_brush.h>

#include <qt_resstream.h>
#include <last.h>

namespace {
    std::unique_ptr<PlaneMarker> g_marker_1;
    std::unique_ptr<PlaneMarker> g_marker_2;
    std::unique_ptr<PlaneMarker> g_marker_3;
    std::unique_ptr<PlaneMarker> g_marker_4;
}

//-----------------------------------------------------------------------------
//
// ---
SketchEditor::SketchEditor(const ObjectList<MathSketch*>& listSketch)
    : m_listSketch(listSketch)
{
}

//-----------------------------------------------------------------------------
//
// ---
SketchEditor::~SketchEditor()
{
}

//-----------------------------------------------------------------------------
//
// ---
void SketchEditor::LoadTestSketch()
{
    for (auto it = m_listSketch.begin(); it != m_listSketch.end(); ++it)
    {
        SPtr<MbPlaneInstance> instance(new MbPlaneInstance(MbPlacement3D()));
        double fOffset = 0.0;
        if (it != m_listSketch.begin())
        {
            MbVisual* pVisual = new MbVisual();
            pVisual->SetColor(MbRGBA(1.0f,0.0f,0.0f));
            MbWidth* pWidthAttr = new MbWidth(2);
            instance->AddAttribute(pVisual);
            instance->AddAttribute(pWidthAttr);
            fOffset = -100.0;
        }

        MbArc* pArc = MbArc::Create(MbCartPoint(100, 20 + fOffset), 
            MbCartPoint(140, 60 + fOffset), MbCartPoint(100, 100 + fOffset));
        instance->AddPlaneItem(pArc);
        instance->AddPlaneItem(new MbArc(MbCartPoint(100, 60+ fOffset), 20.0));
        instance->AddPlaneItem(new MbLineSegment(MbCartPoint(20, 20+ fOffset), MbCartPoint(100, 20+ fOffset)));
        instance->AddPlaneItem(new MbLineSegment(MbCartPoint(100, 100+ fOffset), MbCartPoint(20, 100+ fOffset)));
        instance->AddPlaneItem(new MbLineSegment(MbCartPoint(20, 100+ fOffset), MbCartPoint(20, 20+ fOffset)));
      
        MathSketch* sketch = *(it);
        sketch->Rebuild(*instance);
        // axises
        sketch->AddItem(std::make_shared<MathSketchCurve>(SPtr<MbLineSegment>(new MbLineSegment(MbCartPoint(100, 60 + fOffset), MbCartPoint(122, 60 + fOffset))),LineStyles::Axis));
        sketch->AddItem(std::make_shared<MathSketchCurve>(SPtr<MbLineSegment>(new MbLineSegment(MbCartPoint(100, 60 + fOffset), MbCartPoint(78, 60 + fOffset))), LineStyles::Axis));
        sketch->AddItem(std::make_shared<MathSketchCurve>(SPtr<MbLineSegment>(new MbLineSegment(MbCartPoint(100, 60 + fOffset), MbCartPoint(100, 82 + fOffset))), LineStyles::Axis));
        sketch->AddItem(std::make_shared<MathSketchCurve>(SPtr<MbLineSegment>(new MbLineSegment(MbCartPoint(100, 60 + fOffset), MbCartPoint(100, 38 + fOffset))), LineStyles::Axis));
    }
}

void SketchEditor::InitMarkers(SceneSegment* root)
{
    g_marker_1.reset(new PlaneMarker());
    g_marker_2.reset(new PlaneMarker());
    g_marker_3.reset(new PlaneMarker());
    g_marker_4.reset(new PlaneMarker());

    {
        Painter p(g_marker_1->GetCanvas());
        p.SetPen(Pen(Color(0.0f,1.0f,1.0f),2.0f));
        p.DrawLine({-6.0,0.0}, { 6.0,0.0 });
    }

    {
        Painter p(g_marker_2->GetCanvas());
        p.SetPen(Pen(Color(0.0f, 1.0f, 1.0f), 2.0f));
        p.DrawLine({ -6.0,-6.0 }, { 2.0,6.0 });
        p.DrawLine({ -2.0,-6.0 }, { 6.0,6.0 });
    }

    {
        Painter p(g_marker_3->GetCanvas());
        p.SetPen(Pen(Color(0.0f, 1.0f, 1.0f), 2.0f));
        p.DrawLinesPath({ {0,8.0},{8.0,8.0 },{8.0,0.0} });
    }

    {
        Painter p(g_marker_4->GetCanvas());
        p.SetFillBrush(SolidBrush(Color(0.0f, 1.0f, 1.0f)));
        p.DrawFillRect({ -3,-3 }, { 3,3 });
    }
    double fOffset = 0;
    for (auto it = m_listSketch.begin(); it != m_listSketch.end(); ++it)
    {
        if (it != m_listSketch.begin()) fOffset = -100.0;
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 60,20+ fOffset,0 }, *g_marker_1)), root))->SetRenderLayer(2);
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 60,20+ fOffset,0 }, *g_marker_2)), root))->SetRenderLayer(2);
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 60,100+ fOffset,0 }, *g_marker_1)), root))->SetRenderLayer(2);
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 60,100+ fOffset,0 }, *g_marker_2)), root))->SetRenderLayer(2);
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 20,20+ fOffset,0 }, *g_marker_3)), root))->SetRenderLayer(2);
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 20,100+ fOffset,0 }, *g_marker_4)), root))->SetRenderLayer(2);
        (new SceneSegment(new GeometryRep(new MarkerGeometry({ 20,20+ fOffset,0 }, *g_marker_4)), root))->SetRenderLayer(2);
    }
}

//-----------------------------------------------------------------------------
//
// ---
bool SketchEditor::HitTest(const MbCartPoint & point, double trapSize)
{
    //m_proc_group = m_sketch.FindItems(point, trapSize);
    for (auto it = m_listSketch.begin(); it != m_listSketch.end(); ++it)
    {
        MathSketch* pSketch = *it;
        std::list<SketchItem*> proc_find = pSketch->FindItems(point, trapSize);
        m_proc_group.insert(m_proc_group.cbegin(), proc_find.begin(), proc_find.end());
 
    }
    return !m_proc_group.empty();
}

//-----------------------------------------------------------------------------
//
// ---
void SketchEditor::Select()
{
    if (m_selected_item)
        m_selected_item->Select(false);

    m_selected_item = nullptr;

    if (!m_proc_group.empty())
    {
        m_selected_item = m_proc_group.front();
        m_selected_item->Select(true);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void SketchEditor::Highlight()
{
    if (m_highlighted_item)
        m_highlighted_item->Highlight(false);

    m_highlighted_item = nullptr;

    if (!m_proc_group.empty())
    {
        m_highlighted_item = m_proc_group.front();
        m_highlighted_item->Highlight(true);
    }
}
