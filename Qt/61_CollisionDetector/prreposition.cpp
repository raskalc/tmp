#include "prreposition.h"

#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>

#include <vsn_planemarker.h>
#include <vsn_transform.h>

#include <last.h>


//---------------------------------------------------------------------------------------
// 
// ---
PrReposition::PrReposition(CDetectorSceneWidget::Commands cmd, 
                           CDetectorSceneWidget* pSceneWidget, bool& bRuning)
    : PrBase(pSceneWidget)
    , m_pCurrentComp(nullptr)
    , m_pCurrentSeg(nullptr)
    , m_pTransformWidget(nullptr)
    , m_pMoveProcessX(CreateCurveMoveProcess(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 1, 0, 0 }))))
    , m_pMoveProcessY(CreateCurveMoveProcess(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 0, 1, 0 }))))
    , m_pMoveProcessZ(CreateCurveMoveProcess(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 0, 0, 1 }))))
    , m_pRotateProcessX(CreateRotateProcess(MbAxis3D::xAxis))
    , m_pRotateProcessY(CreateRotateProcess(MbAxis3D::yAxis))
    , m_pRotateProcessZ(CreateRotateProcess(MbAxis3D::zAxis))

{
    SetCustomKey(NodeKey(cmd));

    m_pTransformWidget = new SceneWidget(GetSceneWidget()->graphicsScene(), CreateBaseModel());
    Object::Connect(m_pTransformWidget, &SceneWidget::OnModified, this, &PrReposition::slotTransformObject);

    // assign processes for the axis
    m_pTransformWidget->AssignProcess(1, m_pMoveProcessX);
    m_pTransformWidget->AssignProcess(2, m_pMoveProcessY);
    m_pTransformWidget->AssignProcess(3, m_pMoveProcessZ);

    // assign processes for the each ring
    m_pTransformWidget->AssignProcess(4, m_pRotateProcessX);
    m_pTransformWidget->AssignProcess(5, m_pRotateProcessY);
    m_pTransformWidget->AssignProcess(6, m_pRotateProcessZ);
    m_pTransformWidget->SetVisible(false);

    Object::Connect(pSceneWidget, &CDetectorSceneWidget::signalCurrentObjectModified,
                    this, &PrReposition::slotCurrentObjectModified);
    Object::Connect(m_pTransformWidget, &SceneWidget::OnStartProcess,
                    this, &PrReposition::slotStartProcessWidget);
    Object::Connect(m_pTransformWidget, &SceneWidget::OnStopProcess,
                    this, &PrReposition::slotStopProcessWidget);
    Object::Connect(this, &PrBase::signalReadyChanged,
                    GetSceneWidget(), &CDetectorSceneWidget::slotUpdateCommands);
    GetSceneWidget()->selectManager()->SetSelectionMode(SelectionManager::SingleSelection);
    UpdateSelected(pSceneWidget->currentSegment());
    bRuning = true;
}

//---------------------------------------------------------------------------------------
// 
// ---
PrReposition::~PrReposition()
{
    GetSceneWidget()->selectManager()->ResetSelect();
    VSN_DELETE_AND_NULL(m_pTransformWidget);
    VSN_DELETE_AND_NULL(m_pMoveProcessX);
    VSN_DELETE_AND_NULL(m_pMoveProcessY);
    VSN_DELETE_AND_NULL(m_pMoveProcessZ);
    VSN_DELETE_AND_NULL(m_pRotateProcessX);
    VSN_DELETE_AND_NULL(m_pRotateProcessY);
    VSN_DELETE_AND_NULL(m_pRotateProcessZ);
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::slotCurrentObjectModified(SceneSegment* pSegment)
{
    UpdateSelected(pSegment);
    GetSceneWidget()->selectManager()->CustomUnselectAll();
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::slotTransformObject(SceneWidget* pWidget)
{
    if (m_pCurrentSeg == nullptr)
        return;

    VSN::Features::Transform* pTransform = nullptr;
    for (auto feature : m_pCurrentSeg->GetFeatures())
    {
        if (pTransform = vobject_cast<VSN::Features::Transform*>(feature))
            break;
    }
    if (!pTransform)
    {
        pTransform = new VSN::Features::Transform();
        m_pCurrentSeg->AddFeature(pTransform);
    }

    Matrix3DF mx = pWidget->GetTransform();
    pTransform->SetMatrix(mx);
    m_pTransformWidget->Init(pTransform->GetMatrix());

    if (m_pCurrentComp != nullptr)
        m_pCurrentComp->SetPlacement(MbPlacement3D(mx));

    emit ObjectTransformed();
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::slotStartProcessWidget(SceneWidget* pWidget)
{
    VSN_UNUSED(pWidget);
    SetEnabledFindProcesses(false);
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::slotStopProcessWidget(SceneWidget* pWidget)
{
    VSN_UNUSED(pWidget);
    SetEnabledFindProcesses(true);
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::UpdateSelected(SceneSegment* pCurrentSeg)
{
//    m_pCurrentSeg = nullptr;
    m_pCurrentComp = nullptr;
    
    MbAssembly* pRootAssm = GetRootAssembly();  // The main assembly.
    if (pRootAssm == nullptr)
        return;
    if (pCurrentSeg == nullptr)
        return;

    m_pCurrentSeg = pCurrentSeg;
    Variant value = pCurrentSeg->GetProperty(C3D_PATHITEM_ID);
    auto* pCurrentComp = (MbItem*)pRootAssm->SubItem(value.GetInt());
    if (pCurrentComp != nullptr && pCurrentComp->IsA() == st_Instance)
    {
        m_pCurrentComp = (MbInstance*)pCurrentComp;
        m_pTransformWidget->Init(m_pCurrentComp->GetPlacement().GetMatrixFrom());
        m_pCurrentSeg = GetComponentSegment(m_pCurrentComp, pCurrentSeg);
        if (m_pCurrentSeg != nullptr)
            m_pTransformWidget->SetVisible(true);
    }

    GetSceneWidget()->selectManager()->ResetSelect();
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::CreateObject()
{
    PrBase::CreateObject();
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::CancelObject()
{
    PrBase::CancelObject();
}

//---------------------------------------------------------------------------------------
// 
// ---
void PrReposition::SetEnabledFindProcesses(bool bEnabled)
{
    auto lstFind = GetSceneWidget()->selectManager()->GetObjectPickSelection()->GetFindProcesses();
    for (PrBasicFindSelect* pFind : lstFind)
        pFind->SetEnabled(bEnabled);
}

//---------------------------------------------------------------------------------------
// 
// ---
WidgetProcess* PrReposition::CreateCurveMoveProcess(SPtr<const MbCurve3D> curve, bool local)
{
    auto* process = new MoveWidgetProcess(nullptr);
    process->SetLocator(new CurveScreenCoordLocator(curve, process));
    process->SetConvertPlacement(local ? WidgetConvertPlacements::Widget : WidgetConvertPlacements::Scene);
    return process;
}

//---------------------------------------------------------------------------------------
// 
// ---
WidgetProcess* PrReposition::CreateRotateProcess(const MbAxis3D& axis)
{
    auto* process = new RotateWidgetProcess(axis);
    process->SetStep(Math::PI2 / 72.0);
    return process;
}

//---------------------------------------------------------------------------------------
// 
// ---
std::shared_ptr<Widget3DModel> PrReposition::CreateBaseModel()
{
    const Point3DF origin;
    std::shared_ptr<Widget3DModel> model(new Widget3DModel());

    float l = 70.0f;
    float ln = l * 1.4f;
    float rad = 3.5f;
    const float helfPi = (float) M_PI/2;

    Point3DF pntX{ln + 5, 0, 0}, pntY{0, ln + 5, 0}, pntZ{0, 0, ln + 5};
    model->AddMarker(-1, pntX, MarkerID::labelX);
    model->AddMarker(-1, pntY, MarkerID::labelY);
    model->AddMarker(-1, pntZ, MarkerID::labelZ);

    // add Sphere to 1 state
    model->AddSphere(DefaultItems::Origin, origin, 5, Color(125, 125, 0), 1);
    // add axis x
    model->AddCylinder(DefaultItems::wRight, {}, { l, 0, 0 }, rad, Color(200, 0, 0), 2);
    model->AddCone(DefaultItems::wRight, { l,0,0 }, { ln, 0, 0 }, 5.f, Color(200, 0, 0), 2);
    // add axis y
    model->AddCylinder(DefaultItems::wTop, {}, { 0, l, 0 }, rad, Color(0, 200, 0), 3);
    model->AddCone(DefaultItems::wTop, { 0,l,0 }, { 0, ln, 0 }, 5.f, Color(0, 200, 0), 3);
    // add axis z
    model->AddCylinder(DefaultItems::wFront, {}, { 0, 0, l }, rad, Color(0, 0, 200), 4);
    model->AddCone(DefaultItems::wFront, { 0, 0, l }, { 0, 0, ln }, 5.f, Color(0, 0, 200), 4);
    model->AddTorus(4, origin, Point3DF(l, 0, 0), rad, Color(200, 0, 0), 0.0f, helfPi, 2);
    model->AddTorus(5, origin, Point3DF(0,-l, 0), rad, Color(0, 200, 0), 0.0f, helfPi, 2);
    model->AddTorus(6, origin, Point3DF(0, 0, l), rad, Color(0, 0, 200), helfPi, 0.0f, 2);

    model->InsertState(2, 0);
    model->InsertState(3, 0);
    model->InsertState(4, 0);

    return model;
}
