#include "grabImage.h"
#include "mb_cart_point.h"
#include <QFileDialog>
#include <QColorDialog>
#include <qsize.h>
#include <qt_resstream.h>
#include <qt_aboutscenewidget.h>
#include <vsn_brush.h>
#include <last.h>


/* GrabImage */
GrabImage::GrabImage()
    : m_model(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_pImg(nullptr)
    , m_pProcessCamera(nullptr)
{
    QFile file(":/res/model.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray byteData = file.readAll();
    m_model = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length());

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    PrCameraOrbit* pProcessOrbit = new PrCameraOrbit(graphicsScene(), pTopSegment);
    pProcessOrbit->SetMouseButtonsActivate({ VSN::mb_RButton });
    PrCameraPan* pProcessPan = new PrCameraPan(graphicsScene(), pTopSegment);
    pProcessPan->SetMouseButtonsActivate({ VSN::mb_MButton });
    PrCameraZoomWheel* pProcessZoom = new PrCameraZoomWheel(graphicsScene(), pTopSegment);

    Object::Connect(pProcessOrbit, &PrAbstractCamera::signalDeactivated, this, &GrabImage::slotgrabFrameImage);
    Object::Connect(pProcessPan, &PrAbstractCamera::signalDeactivated, this, &GrabImage::slotgrabFrameImage);
    Object::Connect(pProcessZoom, &PrAbstractCamera::OnCameraModified, this, &GrabImage::slotgrabFrameImage);
#if 0  //Enable scenewidget
    Widget3DModelPtr model(new Widget3DModel());
    model->AddSphere(1, {}, 10, Color(125, 125, 0));
    m_pSceneW = new SceneWidget(graphicsScene(), model,Point3DF(100,100,100));
    m_pLocator = new ModelCoordLocator();
    m_process = new MoveWidgetProcess(m_pLocator);
    m_pSceneW->AssignProcess(1, m_process);
#endif
}

//-----------------------------------------------------------------------------
//
// ---
GrabImage::~GrabImage()
{
    VSN_DELETE_AND_NULL(m_settings.background);
    VSN_DELETE_AND_NULL(m_settings.pCamera);
    VSN_DELETE_AND_NULL(m_pImg);
    VSN_ASSERT(m_pSceneGenerator == nullptr);
#if 0  //Enable scenewidget
    VSN_DELETE_AND_NULL(m_pLocator);
    VSN_DELETE_AND_NULL(m_pSceneW);
    VSN_DELETE_AND_NULL(m_process);
#endif
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    mainLight()->SetDoubleSided(false);

    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    pMarker->SetEnabled(false);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    GlobalFlags::SetFaceCulling(CullFaces::Back);

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    QApplication::setOverrideCursor(Qt::WaitCursor);

    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &GrabImage::slotFinishBuildRep);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    Object::Connect(viewport(), &Viewport::OnProjectionModified, this, &GrabImage::slotgrabFrameImage);
    Object::Connect(graphicsView(), &GraphicsView::OnViewModified, this, &GrabImage::slotgrabFrameImage);
    m_pSceneGenerator->CreateSceneSegment(m_model, pTopSegment);
    m_pSceneGenerator->StartBuildGeometry();

    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::slotFinishBuildRep()
{
    slotBuildAllCompleted();
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    QApplication::restoreOverrideCursor();
    slotgrabFrameImage();
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::slotDeactivated()
{
    if (m_pProcessCamera)
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        m_settings.rect = RectI();
        PointI pntBegin = m_pProcessCamera->GetBeginPoint();
        PointI pntEnd = m_pProcessCamera->GetEndPoint();
        int x = std::min(pntBegin.GetX(), pntEnd.GetX());
        int y = std::min(pntBegin.GetY(), pntEnd.GetY());
        int nWidth = std::max(pntBegin.GetX(), pntEnd.GetX()) - std::min(pntBegin.GetX(), pntEnd.GetX());
        int nHeight = std::max(pntBegin.GetY(), pntEnd.GetY()) - std::min(pntBegin.GetY(), pntEnd.GetY());
        m_settings.rect.Init(x, y, nWidth, nHeight);
        QImage img = grabFrameImage(graphicsView(), m_curImageSize.width(), m_curImageSize.height(), m_settings);
        if (img.isNull())
        {
            QApplication::restoreOverrideCursor();
            return;
        }
        m_image = img;
        img = img.scaled(m_imagelabel.width(), m_imagelabel.height(),Qt::KeepAspectRatio);
        m_imagelabel.setPixmap(QPixmap::fromImage(img));
        m_settings.rect = RectI();
        QApplication::restoreOverrideCursor();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::slotgrabFrameImage()
{
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    QImage img = grabFrameImage(graphicsView(), m_curImageSize.width(), m_curImageSize.height(), m_settings);
    if (img.isNull())
    {
        QApplication::restoreOverrideCursor();
        return;
    }
    m_image = img;
    img = img.scaled(m_imagelabel.width(), m_imagelabel.height(),Qt::KeepAspectRatio);
    m_imagelabel.setPixmap(QPixmap::fromImage(img));
    QApplication::restoreOverrideCursor();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::slotBuildAllCompleted()
{
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::initCamera()
{
    VSN_DELETE_AND_NULL(m_settings.pCamera)
    m_settings.pCamera = new Camera(*viewport()->GetCamera());
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::resetCamera()
{
    VSN_DELETE_AND_NULL(m_settings.pCamera)
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::toImage()
{
    const QString lastUserPath;
    QString filters = "PNG (*.png)";
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Image"), lastUserPath, filters);
#else 
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Image"), lastUserPath, filters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (!fileName.isEmpty())
    {
       m_image.save(fileName);
       update();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::changeColor()
{
    QColor col = QColorDialog::getColor(QColor(), this);
    if (!col.isValid())
        return;
    VSN_DELETE_AND_NULL(m_settings.background);
    m_settings.background = new SolidBrush(Color(col.red(), col.green(), col.blue()));
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
Image  GrabImage::ConvertToImage(const QImage& srcImage)
{
    QImage image = srcImage;
    /// convert to vision image
    Image::Format format = Image::Format::UINT32;
    image = image.convertToFormat(QImage::Format_RGBA8888);
    image = image.mirrored();
    image = image.rgbSwapped();
    Image result;
    result.Init(image.width(), image.height(), format, (const unsigned char*)image.bits());
    return result;
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::changImage()
{
    const QString lastUserPath;
    QString filters = "PNG (*.png)";
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getOpenFileName(this, tr("Save Image"), lastUserPath, filters);
#else 
    const QString fileName = QFileDialog::getOpenFileName(this, tr("Save Image"), lastUserPath, filters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (!fileName.isEmpty())
    {
        VSN_DELETE_AND_NULL(m_settings.background);
        VSN_DELETE_AND_NULL(m_pImg);
        QImage  Img = QImage(fileName);
        m_pImg = new Image(ConvertToImage(Img));
        m_settings.background = new ImageBrush(*m_pImg, {});
        slotgrabFrameImage();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::slotModify()
{ 
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::checkVW(int state)
{
    m_settings.hideViewWidgets = (state == Qt::Checked);
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::checkSW(int state)
{
    m_settings.hideSceneWidgets = (state == Qt::Checked);
    slotgrabFrameImage(); 
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::checkAspectRatio(int state)
{
    m_settings.bAspectRatio = (state == Qt::Checked);
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::changedWidth(int value)
{
    m_curImageSize.setWidth(value);
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::changedHeight(int value)
{
    m_curImageSize.setHeight(value);
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::activated(int nIndex)
{
    VSN_DELETE_AND_NULL(m_settings.background);
    switch (nIndex)
    {
    case 1:
        m_settings.background = new SolidBrush(Color(1, 1, 1,0));
        break;
    default:
        break;
    }
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::activatedCurentSize(int nIndex)
{
    m_curImageSize = m_predefinedSizes[nIndex];
    slotgrabFrameImage();
}

//-----------------------------------------------------------------------------
//
// ---
void GrabImage::setEnableRect(bool bValue)
{
    slotgrabFrameImage();
    if (bValue)
    {
        VSN_DELETE_AND_NULL(m_pProcessCamera);
        m_pProcessCamera = new PrGrabFrameImage(graphicsScene(), graphicsEngine()->GetTopEssence());
        Object::Connect(m_pProcessCamera, &PrGrabFrameImage::signalDeactivated, this, &GrabImage::slotDeactivated);
    }
    else if (!bValue)
    {
        VSN_DELETE_AND_NULL(m_pProcessCamera);
        m_settings.rect = RectI();
    }
}

//-----------------------PrGrabFrameImage----------------------------------------
/// \ru Конструктор для внутреннего использования. \en NO TRANSLATION. \~ 
// ---
PrGrabFrameImage::PrGrabFrameImage(GraphicsScene* pGraphicsScene, Node* parent)
    : Essence(parent)
    , m_bIsActive(false)
    , m_pSuspend(false)
    , m_pRectWidget(nullptr)
{
    
    m_pGraphicsScene = pGraphicsScene;

    m_pMouseHandler = new MouseEventHandler();
    m_pActiveMouseButtonCommand =   new Command();
    m_pActiveMouseButtonInput = new InputCommand();

    m_pMouseDevice = new MouseDevice();

    m_pMouseHandler->SetInteractionDevice(m_pMouseDevice);
    m_pActiveMouseButtonInput->SetInteractionDevice(m_pMouseDevice);

    m_pActiveMouseButtonCommand->AddInput(m_pActiveMouseButtonInput);
    m_pActiveMouseButtonInput->SetButtons({ VSN::mb_LButton });

    m_pCommandContainer = new CommandContainer();
    m_pCommandContainer->AddCommand(m_pActiveMouseButtonCommand);

    // Отключить логическое устройство, когда объект отключен
    Object::Connect(this, &Essence::EnabledModified, m_pCommandContainer, &CommandContainer::SetEnabled);

    Object::Connect(m_pMouseHandler, &MouseEventHandler::MouseMove, this, &PrGrabFrameImage::slotMouseMove);
    Object::Connect(m_pMouseHandler, &MouseEventHandler::MouseDown, this, &PrGrabFrameImage::slotMouseDown);
    Object::Connect(m_pMouseHandler, &MouseEventHandler::MouseUp, this, &PrGrabFrameImage::slotMouseUp);

    AddFeature(m_pMouseHandler);
    AddFeature(m_pCommandContainer);
}

//-----------------------------------------------------------------------------
/// \ru Деструктор. \en Destructor. \~ 
// ---
PrGrabFrameImage::~PrGrabFrameImage()
{

}

//-----------------------------------------------------------------------------
//Слот принимает события от манипулятора мышь
// ---
void PrGrabFrameImage::slotMouseDown(MouseEventObject* pMouse)
{
    m_pntBegin = PointI(pMouse->GetX(), pMouse->GetY());
    m_pRectWidget = new RectangleWidget(m_pGraphicsScene);
    m_pRectWidget->SetColorCross(m_pRectWidget->GetColorCross().GetDark());
    m_pRectWidget->SetColorFillReverse(m_pRectWidget->GetColorFill());
    m_pRectWidget->SetColorBorderReverse(m_pRectWidget->GetColorBorder());
    m_pRectWidget->SetColorCorssReverse(m_pRectWidget->GetColorCross());

    PointF logPos(static_cast<float>(m_pntBegin.GetX()), static_cast<float>(m_pntBegin.GetY()));
    m_pRectWidget->SetBeginPoint(logPos);
    m_pRectWidget->SetEndPoint(logPos);
    m_pntEnd = m_pntBegin;
    emit m_pGraphicsScene->GetViewport()->RefreshScreen();
    emit signalActivated();
    m_bIsActive = true;
}

//-----------------------------------------------------------------------------
// Слот принимает события от манипулятора мышь
// ---
void PrGrabFrameImage::slotMouseMove(MouseEventObject* pMouse)
{
    m_pntEnd = PointI(pMouse->GetX(), pMouse->GetY());
    if (m_bIsActive)
    {
        if (!m_pSuspend)
        {
            PointI pnt = m_pntBegin - PointI(pMouse->GetX(), pMouse->GetY());
            if (pnt.GetManhattanDistance() < Application::GetBeginDragDistance())
                return;
        }
        m_pRectWidget->SetEndPoint(MbCartPoint(m_pntEnd.GetX(), m_pntEnd.GetY()));
        emit m_pGraphicsScene->GetViewport()->RefreshScreen();
    }
}

//-----------------------------------------------------------------------------
// Слот принимает события от манипулятора мышь
// ---
void PrGrabFrameImage::slotMouseUp(MouseEventObject* pMouse)
{
    m_bIsActive = false;
    m_pntEnd = PointI(pMouse->GetX(), pMouse->GetY());
    if (!m_bIsActive)
    {
        VSN_DELETE_AND_NULL(m_pRectWidget);
        if (IsEnabled())
           emit m_pGraphicsScene->GetViewport()->RefreshScreen();
        emit signalDeactivated();
    }
}

//-----------------------------------------------------------------------------
//
// ---
PointI PrGrabFrameImage::GetBeginPoint()
{
    return m_pntBegin;
}

//-----------------------------------------------------------------------------
//
// ---
PointI PrGrabFrameImage::GetEndPoint()
{
    return m_pntEnd;
}

