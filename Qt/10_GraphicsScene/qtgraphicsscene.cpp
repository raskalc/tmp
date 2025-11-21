#include "qtgraphicsscene.h"
#include <vsn_graphicssceneengine.h>
#include <qgraphicssceneevent.h>
#include <QGraphicsProxyWidget>
#include "qtgraphicsview.h"
#include <vsn_sphererep.h>
#include <vsn_geomsamples.h>

#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
QtGraphicsScene::QtGraphicsScene(QWidget* pParent)
    : QGraphicsScene(pParent)
    , m_pSceneEngine(new GraphicsSceneEngine())
{
    m_pSceneEngine->GetGraphicsScene()->GetLight()->SetDoubleSided(false);
//    m_pSceneEngine->GetGraphicsScene()->GetOrientationMarker()->SetCorner(OrientationMarkerWidget::c_BottomLeft);
    m_pSceneEngine->GetGraphicsScene()->AddProcess(new PrCameraOrbit(m_pSceneEngine->GetGraphicsScene()->GetViewport()), ProcessManager::PR_Rotate);
    m_pProxyWidget = addWidget(new TreeSceneView());
    m_pProxyWidget->setZValue(0.1);
    m_pProxyWidget->setFlag(QGraphicsItem::ItemIsMovable);
    m_pProxyWidget->setCacheMode(QGraphicsItem::DeviceCoordinateCache);
    connect(this, SIGNAL(createSegment(SceneSegment*, SceneSegment*)), m_pProxyWidget->widget(), 
        SLOT(slotAppendItem(SceneSegment*, SceneSegment*)), Qt::QueuedConnection);
    createObjects();
}

//-----------------------------------------------------------------------------
// 
// ---
QtGraphicsScene::~QtGraphicsScene()
{
    VSN_DELETE_AND_NULL(m_pSceneEngine);
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::SetSizeViewport(int width, int height)
{
    m_pProxyWidget->setGeometry(QRectF(width - (200 + 4), 10, 200, height - 20));
    if (m_pSceneEngine->GetGraphicsScene() && OpenGLContextInterface::GetCurrentContext() != nullptr)
        m_pSceneEngine->GetGraphicsScene()->GetViewport()->SetSizeViewport(width, height);
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::drawBackground(QPainter* painter, const QRectF& rect)
{
    painter->beginNativePainting();
    static bool bIntOpenGL = false;
    if (!bIntOpenGL)
    {
        initializeGL();
        m_pSceneEngine->PreparingToDisplay();
        m_pSceneEngine->GetGraphicsScene()->GetSceneContent()->GetContainer()->SetUseVertexBufferObjects(true);
        bIntOpenGL = true;
    }
    m_pSceneEngine->GetGraphicsScene()->DrawGL();
    painter->endNativePainting();
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::initializeGL()
{
    m_pSceneEngine->Initialize();
    m_pSceneEngine->GetGraphicsScene()->InitializeGL();
    m_pSceneEngine->GetGraphicsScene()->GetViewport()->SetBackgroundColour(Color(0, 180, 255));
    m_pSceneEngine->GetGraphicsScene()->GetViewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 1000.0));
    m_pProxyWidget->setGeometry(QRectF(sceneRect().right() - (200 + 4), 10, 200, sceneRect().bottom() - 20));
}

//-----------------------------------------------------------------------------
// 
// ---
static double getRandomRange(double limMin, double limMax)
{
    double randValue = (double)qrand() / RAND_MAX;
    return limMin + (limMax - limMin) * randValue;
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::createObjects()
{
    SceneSegment* pTopSegment = m_pSceneEngine->GetGraphicsScene()->GetSceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != NULL);
    pTopSegment->SetObjectName(String("Segment"));
    emit createSegment(pTopSegment, NULL);

//    GeometryRep* pGeometryRep = new GeometryRep(new GeomBoxObject(1.5, 1.5, 1.5));
//    SphereRep* pGeometryRep = new SphereRep();
    SceneSegmentData* pSegmentData = new SceneSegmentData(SceneGenerator::Instance()->CreateBox(2.5, 2.5, 2.5)/*new GeometryRep(new GeomBoxObject(1.5, 1.5, 1.5))*/);

    const double limMin = -25.0;
    const double limMax = 25.0;
    for (int i = 0; i < 3; ++i)
    {
//        SphereRep* pGeometryRep = new SphereRep();
//        GeometryRep* pGeometryRep = new GeometryRep(new GeomBoxObject(1.5, 1.5, 1.5));
//        SceneSegment* pNewSegment = new SceneSegment(pGeometryRep, pTopSegment);
        SceneSegment* pNewSegment = new SceneSegment(pSegmentData);
        MbMatrix3D relativeMatrix;
        MbVector3D vec(getRandomRange(limMin, limMax), getRandomRange(limMin, limMax), getRandomRange(limMin, limMax));
        relativeMatrix.Move(vec);
        pNewSegment->CreateRelativeMatrix(relativeMatrix);
        pTopSegment->AddSegment(pNewSegment);

        pNewSegment->SetObjectName(String("Segment"));
        emit createSegment(pNewSegment, pTopSegment);
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::mousePressEvent(QGraphicsSceneMouseEvent* ev)
{
    QGraphicsScene::mousePressEvent(ev);
    QTransform deviceTransform;
    QGraphicsItem* item = itemAt(ev->scenePos(), deviceTransform);
    if (item)
        return;

    if (m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->IsExistActiveProcess())
        m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->DeactivateProcess();

    QPoint pnt(ev->screenPos());
    CameraEvent event(static_cast<double>(pnt.x()), static_cast<double>(pnt.y()));
    m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->ActivateProcess(ProcessManager::PR_Rotate, &event);

    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::mouseMoveEvent(QGraphicsSceneMouseEvent* ev)
{
    QGraphicsScene::mouseMoveEvent(ev);

    QTransform deviceTransform;
    QGraphicsItem* item = itemAt(ev->scenePos(), deviceTransform);
    if (item)
        return;

    if (m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->IsExistActiveProcess())
    {
        QPoint pnt(ev->screenPos());
        CameraEvent event(static_cast<double>(pnt.x()), static_cast<double>(pnt.y()));
        m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->MoveActivateProcess(&event);
        update();
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void QtGraphicsScene::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    QGraphicsScene::mouseReleaseEvent(event);

    if (m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->IsExistActiveProcess())
        m_pSceneEngine->GetGraphicsScene()->GetProcessManager()->DeactivateProcess();
    update();
}
