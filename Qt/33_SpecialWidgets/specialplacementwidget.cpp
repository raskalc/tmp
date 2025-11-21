#include "specialplacementwidget.h"
#include <QColorDialog>
#include <cur_nurbs3d.h>
#include <mesh.h>
#include <space_instance.h>
#include <vsn_transform.h>
#include <action_solid.h>
#include <cur_arc.h>
#include <qt_colorbutton.h>
#include <last.h>

using namespace Features;

/* SpecialWidgets */
SpecialPlacementWidget::SpecialPlacementWidget()
    : m_pCurentSegment(nullptr)
    , m_pCurvSegment(nullptr)
    , m_pRepEvolution(nullptr)
    , m_trimValue(1.0)
    , m_nState(0)
{
    m_pWidget = new PlacementWidget(graphicsScene());
    QtVision::createProcessesCameraControls(graphicsEngine());

}

//-----------------------------------------------------------------------------
//
// ---
SpecialPlacementWidget::~SpecialPlacementWidget()
{
    VSN_DELETE_AND_NULL(m_pWidget);
    VSN_DELETE_AND_NULL(m_pCurentSegment);
    VSN_DELETE_AND_NULL(m_pCurvSegment);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::Front);
    Object::Connect(m_pWidget, &SceneWidget::OnModified, this, &SpecialPlacementWidget::SlotModify);
    m_pCurentSegment  = new SceneSegment(GeometryFactory::Instance()->CreateBox(20, 20, 20),  sceneContent()->GetRootSegment());
    SlotModify(m_pWidget);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::SlotModify(SceneWidget* item)
{
    Point3DF pnt = item->GetOrigin();
    Transform* transform = nullptr;
    switch (m_nState)
    {
    case 0:
        for (auto feature : m_pCurentSegment->GetFeatures())
            if (transform = vobject_cast<Transform*>(feature)) break;
        if (!transform)
        {
            transform = new Transform();
            m_pCurentSegment->AddFeature(transform);
        }
        transform->SetMatrix(item->GetTransform());
        break;
    case 1:
        if (pnt.x < 1.0)
        {
            item->Init(MbCartPoint3D(1.0, pnt.y, pnt.z));
            pnt = item->GetOrigin();
        }
        if (m_ptrSourceCurve && m_ptrSourceCurve->NearPointProjection(pnt, m_trimValue, true))
        {
            MbCartPoint3D pntInit= pnt;
            m_ptrSourceCurve->PointOn(m_trimValue, pntInit);
            if (pnt.x < 1.0 || IsEqual(0.0, m_trimValue))
            {
                pntInit = MbCartPoint3D(1.0, 0.0, 0.0);
                m_ptrSourceCurve->NearPointProjection(pntInit, m_trimValue, true);
            }
            item->Init(pntInit);
            MbSolid* pSolid = Evolution();
            if (!pSolid) break;
            m_pRepEvolution->SetMathItem(pSolid);
            emit valueConvertXYZChanged(pntInit);
            return;
        }
        break;
    default:
        break;
    }

    emit valueConvertXYZChanged(pnt);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::UpdateScene(int Index)
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    VSN_ASSERT(pTopSegment != nullptr);
    VSN_DELETE_AND_NULL(m_pCurentSegment)
    VSN_DELETE_AND_NULL(m_pCurvSegment)
    m_ptrSourceCurve = nullptr;
    AbsCoordLocator* newLocator = nullptr;
    MbSolid* pSolid = nullptr;
    MbCartPoint3D pnt;
    float fRadius, fLenght;
    switch (Index)
    {
    case 0:
        m_pWidget->Init(pnt);
        m_pCurentSegment  = new SceneSegment(GeometryFactory::Instance()->CreateBox(20, 20, 20),  sceneContent()->GetRootSegment());
        m_pWidget->SetStyle(PlacementWidget::Companent::TriadOXYZ);
        m_pWidget->GetSizeAxis(PlacementWidget::Companent::AxisX, fRadius, fLenght);
        fLenght = 56;
        m_pWidget->SetSizeAxis(PlacementWidget::Companent::AxisX, fRadius, fLenght);
        newLocator = new ModelCoordLocator();
        m_pWidget->SetLocator(PlacementWidget::Companent::Original, newLocator, true);
        emit valueChangedLength((int)fLenght);
        emit valueChangedState(true);
        break;
    case 1:
        CreateCurv();
        newLocator = new CurveScreenCoordLocator(m_ptrSourceCurve);
        m_ptrSourceCurve->PointOn(m_trimValue, pnt);
        m_pWidget->SetStyle(PlacementWidget::Companent::Original | PlacementWidget::Companent::AxisX);
        m_pWidget->Init(pnt);
        m_pWidget->GetSizeAxis(PlacementWidget::Companent::AxisX, fRadius, fLenght);
        fLenght = 25.0;
        m_pWidget->SetSizeAxis(PlacementWidget::Companent::AxisX, fRadius, fLenght);
        m_pWidget->SetLocator(PlacementWidget::Companent::Original, newLocator,false);
        pSolid = Evolution();
        m_pRepEvolution = new MathRepresentation();
        m_pRepEvolution->SetBuildType(CommandType::Synchronous);
        m_pRepEvolution->SetMathItem(pSolid);
        m_pCurentSegment = new SceneSegment(m_pRepEvolution, pTopSegment);
        emit valueChangedLength((int)fLenght);
        emit valueChangedState(false);
        break;
    default:
        break;
    }
    m_nState = Index;
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    updateWidget();
}

//-----------------------------------------------------------------------------
//  
// ---
void SpecialPlacementWidget::CreateCurv()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    SArray<MbCartPoint3D> points;
    points.Add({ 0, 0, 0 });
    points.Add({ 30, 10, 10 });
    points.Add({ 60, -10, 0 });
    points.Add({ 90, -10, 0 });
    m_ptrSourceCurve = MbNurbs3D::Create(3, points, false, nullptr);
    MathRepresentation* pNurbs = new MathRepresentation();
    pNurbs->SetBuildType(CommandType::Synchronous);
    SPtr<MbSpaceInstance> inst(new MbSpaceInstance(*m_ptrSourceCurve));
    SPtr<MbMesh> pMesh(new MbMesh());
    inst->CalculateMesh(MbStepData(ist_SpaceStep, 0.02), MbFormNote(), *pMesh);
    pNurbs->SetMathItem(pMesh);

    m_pCurvSegment = new SceneSegment(pNurbs, pTopSegment);
}

//-----------------------------------------------------------------------------
//  
// ---
MbSolid* SpecialPlacementWidget::Evolution()
{
    SPtr<MbArc> ptrArc(new MbArc(5));
    MbContour* pContour = new MbContour(std::vector<MbCurve*>{ ptrArc.get() }, false);
    MbPlacement3D placement(MbCartPoint3D(), MbVector3D::xAxis);

    RPArray<MbContour> contours;
    contours.Add(pContour);

    MbSurface* surface = new MbPlane(placement);
    MbSweptData curves = MbSweptData(*surface, contours);
    EvolutionValues  pExtParams;
    MbSNameMaker* pNameMaker = new MbSNameMaker(10, MbSNameMaker::i_SideNone, 12);
    PArray<MbSNameMaker> nameMakers;
    nameMakers.Add(pNameMaker);

    MbNurbs3D * pCopy = m_ptrSourceCurve->Trimm(0,m_trimValue,1);

    MbSpine* spine = &MbSpine::Create(*pCopy, true, true);
 

    MbSNameMaker operNames(ct_CurveEvolutionSolid, MbSNameMaker::i_SideNone, 0);
    operNames.SetVersion(MbNameVersion());

    MbSNameMaker cNames(ct_CurveSweptSolid, MbSNameMaker::i_SideNone, 0);
    MbSNameMaker sNames(ct_CurveSweptSolid, MbSNameMaker::i_SideNone, 0);

    PArray<MbSNameMaker> contoursNames(1, 0, false);
    contoursNames.Add(&cNames);

    c3d::SolidSPtr resSolid;
    const MbEvolutionShellParams evShellParams{ curves, *spine, pExtParams, operNames, contoursNames, sNames };
    MbResultType eType = ::EvolutionShell(evShellParams, resSolid);
    return  eType == rt_Success ? resSolid.detach() : nullptr;
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangeColorO(const QColor& color)
{
    m_pWidget->SetColor(PlacementWidget::Companent::Original, Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangeColorX(const QColor& color)
{
    m_pWidget->SetColor(PlacementWidget::Companent::AxisX, Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangeColorY(const QColor& color)
{
    m_pWidget->SetColor(PlacementWidget::Companent::AxisY, Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangeColorZ(const QColor& color)
{
    m_pWidget->SetColor(PlacementWidget::Companent::AxisZ, Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangeHightLight(const QColor& color)
{
    m_pWidget->SetHighlightColor(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangedRadiusOrg(int nValue)
{
    m_pWidget->SetSizeOriginal(nValue);
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangedLengthX(int nValue)
{
    float fRadius=0; 
    float fAxis=0;
    m_pWidget->GetSizeAxis(PlacementWidget::Companent::AxisX, fRadius, fAxis);
    m_pWidget->SetSizeAxis(PlacementWidget::Companent::AxisX, fRadius,nValue);
    update();
}
//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangedLengthY(int nValue)
{
    float fRadius=0; 
    float fAxis=0;
    m_pWidget->GetSizeAxis(PlacementWidget::Companent::AxisY, fRadius, fAxis);
    m_pWidget->SetSizeAxis(PlacementWidget::Companent::AxisY, fRadius,nValue);
    update();
}
//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::ChangedLengthZ(int nValue)
{
    float fRadius=0; 
    float fAxis=0;
    m_pWidget->GetSizeAxis(PlacementWidget::Companent::AxisZ, fRadius, fAxis);
    m_pWidget->SetSizeAxis(PlacementWidget::Companent::AxisZ, fRadius,nValue);
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::enableChangedO(int )
{
    PlacementWidget::Companents eTypes = m_pWidget->GetStyle();
    m_pWidget->SetStyle(eTypes ^ PlacementWidget::Companent::Original);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::enableChangedX(int )
{
    PlacementWidget::Companents eTypes = m_pWidget->GetStyle();
    m_pWidget->SetStyle(eTypes ^ PlacementWidget::Companent::AxisX);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::enableChangedY(int )
{
    PlacementWidget::Companents eTypes = m_pWidget->GetStyle();
    m_pWidget->SetStyle(eTypes ^ PlacementWidget::Companent::AxisY);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::enableChangedZ(int )
{
    PlacementWidget::Companents eTypes = m_pWidget->GetStyle();
    m_pWidget->SetStyle(eTypes ^ PlacementWidget::Companent::AxisZ);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::SetChecked(bool checked)
{
    m_pWidget->SetHighlightEnable(checked);
}

//---------------------------------------------------------------------------
//
// ---
void SpecialPlacementWidget::valueConvertXYZChanged(const Point3DF& pnt)
{
    emit valueConvertXChanged(QString::number(pnt.x));
    emit valueConvertYChanged(QString::number(pnt.y));
    emit valueConvertZChanged(QString::number(pnt.z));
}
