#include "usercameraprocess.h"
#include <vsn_geomsamples.h>
#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
CustomProcessView::CustomProcessView(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
{
    createScene();
    m_pProcess = new CameraProcess(graphicsView());
    m_pProcess->SetMouseButtonsActivate({ VSN::mb_LButton });

    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);
}

//-----------------------------------------------------------------------------
// initializes OpenGL
// ---
void CustomProcessView::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetBackgroundColour(Color(74, 74, 74));
    mainLight()->SetDoubleSided(false);
    GlobalFlags::SetFaceCulling(CullFaces::Back);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    ObjectPickSelection* pickSelection = objectPickSelection(); pickSelection->SetHoverEnabled(true);
//    pickSelection->SetBodyPickEnabled(true);
}

//----------------------------------------------------------------------------
// 
// ---
void CustomProcessView::createScene()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != NULL);
    SceneSegment* pNewSegment = new SceneSegment(GeometryFactory::Instance()->CreateBox(30, 30, 30));
    pNewSegment->GetTransform().Move(Vector3DF(-35.0f, 0.0f, 0.0f));
    pTopSegment->AddSegment(pNewSegment);

    pNewSegment = new SceneSegment(GeometryFactory::Instance()->CreateBox(20, 20, 20));
    pNewSegment->GetTransform().Move(Vector3DF(0.0f, 0.0f, 0.0f));
    pTopSegment->AddSegment(pNewSegment);

    pNewSegment = new SceneSegment(GeometryFactory::Instance()->CreateBox(10, 10, 10));
    pNewSegment->GetTransform().Move(Vector3DF(30.0f, 0.0f, 0.0f));
    pTopSegment->AddSegment(pNewSegment);
}

//----------------------------------------------------------------------------
// 
// ---
void CustomProcessView::slotSwitchRotateType(bool check)
{
    VSN_UNUSED(check);
    QObject* pSender = QObject::sender();
    if (pSender->objectName() == QString("rotateAroundAxisUpVector"))
        m_pProcess->SetRotateType(CameraProcess::rotateAroundAxisUpVector);
    if (pSender->objectName() == QString("rotateAroundAxisX"))
        m_pProcess->SetRotateType(CameraProcess::rotateAroundAxisX);
    else if (pSender->objectName() == QString("rotateAroundAxisY"))
        m_pProcess->SetRotateType(CameraProcess::rotateAroundAxisY);
    else if (pSender->objectName() == QString("rotateAroundAxisZ"))
        m_pProcess->SetRotateType(CameraProcess::rotateAroundAxisZ);
}


/* CameraProcess*/
CameraProcess::CameraProcess(GraphicsView* pGraphicsView)
    : PrAbstractCamera(pGraphicsView->GetGraphicsScene(), pGraphicsView->GetSceneContent()->GetRootSegment())
    , m_pView(pGraphicsView)
    , m_rotateType(rotateAroundAxisUpVector)
    , m_sign(0.0f)
{
    m_rotationCenter.SetZero();
    SetLinearSpeed(5.0f);
}

//-----------------------------------------------------------------------------
// Destructor
// ---
CameraProcess::~CameraProcess()
{
}

//-----------------------------------------------------------------------------
// Rotates camera around the given axis
// ---
void CameraProcess::RotateAroundAxis(const PointF& ta, float dt)
{
    VSN_UNUSED(ta);
    VSN_UNUSED(dt);
    Viewport* pViewport = GetViewport();
    VSN_ASSERT(pViewport != nullptr);

    Camera* pCamera = pViewport->GetCamera();
    MbCartPoint scrPnt(GetCurrentPoint().GetX(), GetCurrentPoint().GetY());
    MbCartPoint pnt = scrPnt;
    int w, h; pViewport->GetViewportSize(w, h);

    float rotSpeed = GetLinearSpeed();
    float width = static_cast<float>(w);
    float height = static_cast<float>(h);

    float alpha = -((pnt.x - m_oldVector.x) / width) * rotSpeed/* * dt*/;
    float beta = ((pnt.y - m_oldVector.y) / height) * rotSpeed/* * dt*/;

    Matrix3DF rotationVMatrix;
    // rotation around the vertical axis of the screen 
    Vector3DF vecRotate = pCamera->GetUpVector();
    // rotation around a specific axis
    if (m_rotateType == rotateAroundAxisX)
        vecRotate = Vector3DF(1.0f, 0.0f, 0.0f);
    else if (m_rotateType == rotateAroundAxisY)
        vecRotate = Vector3DF(0.0f, 1.0f, 0.0f);
    else if (m_rotateType == rotateAroundAxisZ)
        vecRotate = Vector3DF(0.0f, 0.0f, 1.0f);
    rotationVMatrix.Rotate(m_rotationCenter, vecRotate, alpha * m_sign);
    pCamera->Transform(rotationVMatrix);

    if (m_rotateType == rotateAroundAxisUpVector)
    {
        // rotation around the horizontal axis of the screen
        Vector3DF incidentVector = -pCamera->GetForward();
        Vector3DF rightVector = incidentVector | pCamera->GetUpVector();
        if (!rightVector.IsDegenerate())
        {
            Matrix3DF rotationHMatrix;
            rotationHMatrix.Rotate(m_rotationCenter, rightVector, beta);
            pCamera->Transform(rotationHMatrix);
        }
    }
    m_oldVector.Init(pnt.x, pnt.y, 0.0f);
}

//-----------------------------------------------------------------------------
// Activates the process
// ---
void CameraProcess::Activate()
{
    Viewport* pViewport = GetViewport();
    VSN_ASSERT(pViewport != nullptr);
    m_rotationCenter.SetZero();

    // Output data located at the specified coordinates
    PickData data = m_pView->GetSceneEngine()->GetObjectPickSelection()->HitTest(GetCurrentPoint());
    if (SceneSegment* pSceneSegment = m_pView->GetGraphicsScene()->GetSceneContent()->GetSegment(data.m_essenceKey))
        m_rotationCenter = pSceneSegment->GetBoundingBox().GetCenter();

    MbCartPoint scrPnt(GetCurrentPoint().GetX(), GetCurrentPoint().GetY());
    MbCartPoint pnt = scrPnt;
    m_oldVector.Init(pnt.x, pnt.y, 0.0f);

    Camera* pCamera = pViewport->GetCamera();
    // calculation of the angle sign  
    m_sign = pCamera->GetDefaultUpVector() * pCamera->GetUpVector();
    m_sign = m_sign <= 0.0 ? 1.0 : m_sign / fabs(m_sign);
}

//-----------------------------------------------------------------------------
// Deactivates the process
// ---
void CameraProcess::Deactivate()
{
    m_rotationCenter.SetZero();
}

//-----------------------------------------------------------------------------
// Processes the mouse move event
// ---
void CameraProcess::MouseMove(float dt)
{
    // Rotates camera around the given axis
    RotateAroundAxis(GetCurrentPoint(), dt);
}
