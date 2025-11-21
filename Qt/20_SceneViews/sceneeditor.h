#ifndef __VSN_SCENEEDITOR_H
#define __VSN_SCENEEDITOR_H

#include <op_swept_parameter.h>

#include <qt_openglwidget.h>
#include <vsn_graphicssceneengine.h>
#include <vsn_mathrepresentation.h>
#include <qevent.h>

using namespace VSN;

class SceneView;
///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
struct SelectObjectInfo
{
    NodeKey m_segmentId   = {};
    uint    m_indexBody   = 0;
    uint    m_primitiveId = 0;

    SelectObjectInfo() = default;

    SelectObjectInfo( NodeKey segmentId, uint indexBody, uint primitiveId)
        : m_segmentId  ( segmentId )
        , m_indexBody  ( indexBody )
        , m_primitiveId( primitiveId )
    {}

    bool operator == (const SelectObjectInfo & other) const
    {
        return m_segmentId == other.m_segmentId &&
               m_indexBody == other.m_indexBody &&
            m_primitiveId == other.m_primitiveId;
    }

    bool operator != (const SelectObjectInfo & other) const
    {
        return m_segmentId != other.m_segmentId ||
               m_indexBody != other.m_indexBody ||
               m_primitiveId != other.m_primitiveId;
    }
};


///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
class SceneEditor : public QObject, public Object
{
    Q_OBJECT
    VSN_OBJECT(SceneEditor)
public:
    SceneEditor(GraphicsSceneEnginePtr ptrEngine);
    virtual ~SceneEditor();
    // initialize scene 
    void initializeScene();
public Q_SLOTS:
    bool depthChanged(double);
    bool angleChanged(double);

    double angleValue() const { return m_angleValue; }
    double depthValue() const { return m_depthValue; };

    void createOperation();
    void slotObjectHoverMove(PickSelectionEventPtr event);
    void changeRenderMode(RenderMode mode);
    void changeOrientation( Orientation orientation );
Q_SIGNALS:
    void updateScene();
    void resetAngle(double);
protected:
    bool createExtrusionSolid();
private:
    GraphicsSceneEnginePtr m_ptrEngine;
    bool   m_initialize = false;
    double m_depthValue = 100.0;
    double m_angleValue = 0.0;
    MbPlacement3D m_placement;
    SPtr<MbContour> m_pContour2D;
    MathRepresentation* m_pEditSolid;
    SceneSegment* m_pSegmentEditSolid;
    SelectObjectInfo m_hoverInfo;
};


#endif // __VSN_SCENEEDITOR_H
