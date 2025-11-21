#ifndef __INPUTPROCCESS_H
#define __INPUTPROCCESS_H

#include "vsn_process.h"
#include <vsn_graphicsview.h>
#include <vsn_selectionmanager.h>
#include <vsn_lineardimensionrep.h>
#include <vsn_diameterdimensionrep.h>
#include <vsn_radialdimensionrep.h>
#include <vsn_angledimensionrep.h>
#include <vsn_commentrep.h>
#include <QMouseEvent>

using namespace VSN;
class MbModel;
class MbSolid;
class MbCartPoint3D;

///////////////////////////////////////////////////////////////////////////////
//
// InputProcessBase
//
///////////////////////////////////////////////////////////////////////////////
class InputProcessBase : public Essence
{
public:
    enum ModeMeasure
    {
        mm_None,
        mm_State1,
        mm_State2,
        mm_End
    };
    VSN_OBJECT(InputProcessBase)
public:
    InputProcessBase(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager,  GraphicsView* pGraphicsView, Node* pParent = nullptr);
public:
    virtual ~InputProcessBase();
public :
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
public:
    void slotItemSelectModified();
public:
    virtual void ItemSelectVertex(MbSolid* pSolid, uint32 nMathPrimitive);
    virtual void ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
    virtual void ItemSelectFace(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
public:
    MbCartPoint3D mapPointOnPlane(int x, int y, const MbCartPoint3D pntOrg);
protected:
    SelectionManager* m_pSelectManager;
    GraphicsView* m_pGraphicsView;
    MbModel* m_ptrModel;
    SceneSegment* m_pSegment;
    bool m_bConstract;
public:
    ModeMeasure m_mode;
public:
    VSN_SIGNAL(Public, EndProcess, void EndProcess())
};

///////////////////////////////////////////////////////////////////////////////
//
// InputLinearDimension
//
///////////////////////////////////////////////////////////////////////////////
class InputLinearDimension : public InputProcessBase
{
    VSN_OBJECT(InputLinearDimension)
public:
    InputLinearDimension(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager,GraphicsView* pGraphicsView, Node* pParent = nullptr);
public:
    virtual ~InputLinearDimension();
public:
    virtual void ItemSelectVertex(MbSolid* pSolid, uint32 nMathPrimitive);
    virtual void ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
public:
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
public:
    MbCartPoint3D* m_point1;
    MbCartPoint3D* m_point2;
    LinearDimensionRep* m_pLinearDimensionRep;
};


///////////////////////////////////////////////////////////////////////////////
//
// InputAngleDimensions
//
///////////////////////////////////////////////////////////////////////////////
class InputAngleDimensions : public InputProcessBase
{
    VSN_OBJECT(InputAngleDimensions)
public:
    InputAngleDimensions(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager, GraphicsView* pGraphicsView, Node* pParent = nullptr);
public:
    virtual ~InputAngleDimensions();
public:
    virtual void ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
public:
    AngleDimensionRep* m_pAngelDimensionRep;
    MbCurveEdge* m_pEdgeStart;
};

///////////////////////////////////////////////////////////////////////////////
//
// InputRadialDimension
//
///////////////////////////////////////////////////////////////////////////////
class InputRadialDimension : public InputProcessBase
{
    VSN_OBJECT(InputRadialDimension)
public:
    InputRadialDimension(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager, GraphicsView* pGraphicsView, Node* pParent = nullptr);
public:
    virtual ~InputRadialDimension();
public:
    virtual void ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
public:
    RadialDimensionRep* m_pRadialDimensionRep;
};

///////////////////////////////////////////////////////////////////////////////
//
// InputDiameterDimension
//
///////////////////////////////////////////////////////////////////////////////
class InputDiameterDimension : public InputProcessBase
{
    VSN_OBJECT(InputDiameterDimension)
public:
    InputDiameterDimension(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager, GraphicsView* pGraphicsView, Node* pParent = nullptr);
public:
    virtual ~InputDiameterDimension();
public:
    virtual void ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
public:
    DiameterDimensionRep* m_pDiameterDimensionRep;
};

///////////////////////////////////////////////////////////////////////////////
//
// InputAngleDimensions
//
///////////////////////////////////////////////////////////////////////////////
class InputComment : public InputProcessBase
{
    VSN_OBJECT(InputComment)
public:
    InputComment(SPtr<MbModel> ptrModel, SelectionManager* pSelectManager, GraphicsView* pGraphicsView, Node* pParent = nullptr);
public:
    virtual ~InputComment();
public:
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
public:
    virtual void ItemSelectVertex(MbSolid* pSolid, uint32 nMathPrimitive);
    virtual void ItemSelectEdge(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
    virtual void ItemSelectFace(SPtr<MbSolid> ptrSolid, uint32 nMathPrimitive);
public:
    MbCartPoint3D* m_point1;
    MbCartPoint3D* m_point2;
    CommentRep* m_pCommentRep;
};


#endif // _INPUTPROCCESS_H
