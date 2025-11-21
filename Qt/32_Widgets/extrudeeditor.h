#ifndef __EXTRUDEEDITOR_H
#define __EXTRUDEEDITOR_H

#include <QObject>
#include <vsn_vision.h>
#include <vsn_viewport.h>
#include <vsn_graphicsscene.h>

class MbSolid;

namespace VSN {

class SceneWidget;
class SceneSegment;
class MathRepresentation;
class ExtrudeEditor : public QObject, public VSN::Object
{
    Q_OBJECT
    VSN_OBJECT(ExtrudeEditor);
public:
    ExtrudeEditor( GraphicsScene * scene );
    virtual ~ExtrudeEditor();
protected:
    // build geometry
    void      Build();
    bool      BuildContour();
    MbSolid * Extrude();
protected:
    // update position of the widgets
    void CorrectExtrusionWidget();
    void CorrectWidgets();
    // update position of the sketch
    void CorrectSketchPlacement();
    // add widget point
    void AddWidget( uint32_t index );
public:
    void Show();
    void Hide();
public:
    VSN_SLOT(Public, slotModify, void slotModify(SceneWidget*));
private:
    GraphicsScene *       m_pScene   = nullptr;
    SceneSegment *        m_root     = nullptr;

    MathRepresentation *      m_pMathGeom       = nullptr;
    MathRepresentation *      m_pMathContour    = nullptr;
    Features::Transform*      m_sketchPosition  = nullptr;
    SceneWidget *             m_extrusionWidget = nullptr;
    std::vector<SceneWidget*> m_contourWidgets;

    std::vector<MbCartPoint>  m_points;
    SPtr<MbContour>           m_pContour;
    MbPlacement3D             m_placement;
    double                    m_height = 3.0;
};

} // namespace VSN

#endif