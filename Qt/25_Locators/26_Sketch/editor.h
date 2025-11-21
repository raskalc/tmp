#ifndef __EDITOR_H
#define __EDITOR_H

#include <QObject>
#include <curve.h>
#include <cur_line_segment.h>
#include <vsn_viewport.h>
#include <vsn_sketch.h>
#include <vsn_scenesegment.h>
#include <vsn_gridgeometry.h>

using namespace VSN;

/* SketchEditor */
class SketchEditor : public QObject, public Object
{
    Q_OBJECT
    VSN_OBJECT(SketchEditor)
public:
    SketchEditor(const ObjectList<MathSketch*>& listSketch);
    virtual ~SketchEditor();
public Q_SLOTS:
    // search objects return true if there is a result
    bool HitTest( const MbCartPoint& point, double trapSize);
    // select the hit group
    void Select();
    // highlight the hit group
    void Highlight();
public:
    void LoadTestSketch();
    void InitMarkers(SceneSegment* root);
    const ObjectList<MathSketch*>& GetSketch() const { return m_listSketch; }
private:
    ObjectList<MathSketch*> m_listSketch;
    std::list<SketchItem*> m_proc_group;
    SketchItem* m_selected_item    = nullptr;
    SketchItem* m_highlighted_item = nullptr;
};

#endif