#ifndef __NURBSEDITOR_H
#define __NURBSEDITOR_H

#include <QObject>
#include <vsn_viewport.h>
#include <vsn_graphicsscene.h>
#include <vsn_prchangewidget.h>
#include <cur_line3d.h>
#include <vsn_lineardimensionrep.h>

namespace VSN {

class WidgetBase;
class SceneWidget;
class SceneSegment;
class MathRepresentation;
class NurbsEditor : public QObject, public VSN::Object
{
    Q_OBJECT
    VSN_OBJECT(NurbsEditor);
public:
    NurbsEditor( GraphicsScene * scene );
    virtual ~NurbsEditor();
public:
    /// build geometry
    void Build();
public:
    void Hide();
    void Show();
protected:
    /// add point widget into scene
    void AddPointWidget(uint32_t index, MbCartPoint3D position);
    /// update position of the trimming widget
    void UpdateTrimmingWidget();
    LinearDimensionRep * InitDimension(const MbCartPoint3D & pos);
public:
    VSN_SLOT(Public, slotActivate, void slotActivate(WidgetBase*));
    VSN_SLOT(Public, slotModify, void slotModify(SceneWidget*));
    VSN_SLOT(Public, slotTrimming, void slotTrimming(SceneWidget*));

    VSN_SLOT(Public, slotStartMove, void slotStartMove(WidgetBase*,int element));
    VSN_SLOT(Public, slotStopMove, void slotStopMove(WidgetBase*));
private:
    SArray<MbCartPoint3D> m_points;
    GraphicsScene *       m_pScene    = nullptr;
    SceneSegment*         m_root      = nullptr;
    SPtr<MbNurbs3D>       m_sourceCurve; // source nurbs
    MathRepresentation *  m_nurbs_1   = nullptr;
    MathRepresentation *  m_nurbs_2   = nullptr;
    MathRepresentation *  m_polyline  = nullptr;
    double                m_trimValue = 0.0;

    std::vector<SceneWidget*>  m_widgets;
    SceneWidget*               m_trimmingWidget = nullptr;
    SceneWidget*               m_activeWidget = nullptr;
    WidgetProcessPtr           m_trimProcess; //  process of moving trimming widget by curve

    SceneSegment * m_pDimensionSegment = nullptr;
    LinearDimensionRep * m_pDimension = nullptr;
    MbCartPoint3D        m_startPosition;
    MbPlacement3D        m_dimPlacement;
};

} // namespace VSN

#endif