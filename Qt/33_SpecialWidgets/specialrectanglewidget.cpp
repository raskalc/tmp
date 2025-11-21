#include "specialrectanglewidget.h"
#include <QColorDialog>
#include <qt_colorbutton.h>
#include <last.h>

#define  ZEROPOINT 0.0
#define  INACTIVEMOVE 20.0

/* SpecialWidgets */
SpecialRectangleWidget::SpecialRectangleWidget()
{
    m_pWidget = nullptr;
    m_pProcessSpecialRectangleWidget = nullptr;
    m_pTextGeometry = nullptr;
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
//
// ---
SpecialRectangleWidget::~SpecialRectangleWidget()
{
    VSN_DELETE_AND_NULL(m_pWidget);
    VSN_DELETE_AND_NULL(m_pProcessSpecialRectangleWidget);
    VSN_DELETE_AND_NULL(m_pTextGeometry);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::ChangeColorFill(const QColor& color)
{
    m_pWidget->SetColorFill(Color(color.red(), color.green(), color.blue(), m_ColorFillAlpha));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::ChangeColorBorder(const QColor& color)
{
    m_pWidget->SetColorBorder(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::ChangeColorCross(const QColor& color)
{
    m_pWidget->SetColorCross(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::ChangeColorFillReverse(const QColor& color)
{
    m_pWidget->SetColorFillReverse(Color(color.red(), color.green(), color.blue(), m_ColorFillReverseAlpha));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::ChangeColorBorderReverse(const QColor& color)
{
    m_pWidget->SetColorBorderReverse(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::ChangeColorCrossReverse(const QColor& color)
{
    m_pWidget->SetColorCorssReverse(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::EnableChangedCross(int value)
{
    m_pWidget->SetEnabledCross(!!value);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::SlotModifyProcess()
{
    if (!m_pProcessSpecialRectangleWidget->IsActive()) return;

    emit valueConvertBeginPointX(QString::number(m_pWidget->GetBeginPoint().GetX()));
    emit valueConvertBeginPointY(QString::number(m_pWidget->GetBeginPoint().GetY()));

    emit valueConvertEndPointX(QString::number(m_pWidget->GetEndPoint().GetX()));
    emit valueConvertEndPointY(QString::number(m_pWidget->GetEndPoint().GetY()));

    emit valueConvertCenterPointX(QString::number(m_pWidget->GetCenterPoint().GetX()));
    emit valueConvertCenterPointY(QString::number(m_pWidget->GetCenterPoint().GetY()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::SlotDeactivatedProcess()
{
    emit valueConvertBeginPointX(QString::number(ZEROPOINT));
    emit valueConvertBeginPointY(QString::number(ZEROPOINT));

    emit valueConvertEndPointX(QString::number(ZEROPOINT));
    emit valueConvertEndPointY(QString::number(ZEROPOINT));

    emit valueConvertCenterPointX(QString::number(ZEROPOINT));
    emit valueConvertCenterPointY(QString::number(ZEROPOINT));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::changedColorFillAlpha(int nValue)
{
    m_ColorFillAlpha = nValue;
    const Color col = m_pWidget->GetColorFill();
    m_pWidget->SetColorFill(Color(col.GetRed(), col.GetGreen(), col.GetBlue(), m_ColorFillAlpha));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::changedColorFillReverseAlpha(int nValue)
{
    m_ColorFillReverseAlpha = nValue;
    const Color col = m_pWidget->GetColorFillReverse();
    m_pWidget->SetColorFillReverse(Color(col.GetRed(), col.GetGreen(), col.GetBlue(), nValue));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::changedWidthBorder(int nValue)
{
    m_pWidget->SetWidthBorder(nValue);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialRectangleWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    m_pWidget = new RectangleWidget(graphicsScene());
    m_pWidget->SetVisible(false);
    m_pProcessSpecialRectangleWidget = new ProcessSpecialRectangleWidget(graphicsScene(), m_pWidget, graphicsEngine()->GetTopEssence());
    m_ColorFillAlpha = m_pWidget->GetColorFill().GetAlpha();
    m_ColorFillReverseAlpha = m_pWidget->GetColorFillReverse().GetAlpha();

    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::Front);
    SlotDeactivatedProcess();
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &SpecialRectangleWidget::SlotModifyProcess);
    Object::Connect(m_pProcessSpecialRectangleWidget, &ProcessSpecialRectangleWidget::signalDeactivated, this, &SpecialRectangleWidget::SlotDeactivatedProcess);

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    m_pTextGeometry = GeometryFactory::Instance()->CreateText(WString("Hold down the LMB and pull the mouse."), 30);
    m_pTextGeometry->SetOrientation(LabelGeometry::TextOrientation::ScreenOnly);
    new SceneSegment(new GeometryRep(m_pTextGeometry), pTopSegment);
}

//-----------------------ProcessSpecialRectangleWidget----------------------------------------
/// \ru Конструктор для внутреннего использования. \en NO TRANSLATION. \~ 
// ---
ProcessSpecialRectangleWidget::ProcessSpecialRectangleWidget(GraphicsScene* pGraphicsScene, RectangleWidget* pWidget, Node* parent)
    : Essence(parent)
    , m_bIsActive(false)
    , m_pSuspend(false)
{
    m_pGraphicsScene = pGraphicsScene;
    m_pWidget = pWidget;

    m_pWidget->SetVisible(false);

    m_pMouseHandler = new MouseEventHandler();
    m_pActiveMouseButtonCommand = new Command();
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

    Object::Connect(m_pActiveMouseButtonCommand, &Command::OnActiveModified, this, &ProcessSpecialRectangleWidget::slotActiveModified);
    Object::Connect(m_pMouseHandler, &MouseEventHandler::MouseMove, this, &ProcessSpecialRectangleWidget::slotMouseMove);

    AddFeature(m_pMouseHandler);
    AddFeature(m_pCommandContainer);
}

//-----------------------------------------------------------------------------
/// \ru Деструктор. \en Destructor. \~ 
// ---
ProcessSpecialRectangleWidget::~ProcessSpecialRectangleWidget()
{
}

//-----------------------------------------------------------------------------
//
// ---
bool ProcessSpecialRectangleWidget::IsActive() const
{
    return static_cast<const bool>(m_bIsActive);
}

//-----------------------------------------------------------------------------
//
// ---
void ProcessSpecialRectangleWidget::slotActiveModified(bool bIsActive)
{
    if (bIsActive)
    {
        m_pWidget->SetVisible(true);
        m_pntBegin = m_pntEnd;
        m_pWidget->SetBeginPoint(m_pntBegin);
        m_pWidget->SetEndPoint(m_pntEnd);
        emit m_pGraphicsScene->GetViewport()->RefreshScreen();
    }

    m_bIsActive = bIsActive;
    if (!m_bIsActive)
    {
        m_pWidget->SetVisible(false);
        if (IsEnabled())
        {
            emit m_pGraphicsScene->GetViewport()->RefreshScreen();
            emit signalDeactivated();
        }
    }
}

//-----------------------------------------------------------------------------
//
// ---
void ProcessSpecialRectangleWidget::slotMouseMove(MouseEventObject* pMouse)
{
    m_pntEnd = PointF(pMouse->GetX(), pMouse->GetY());
    if (m_bIsActive)
    {
        if ((std::abs(m_pntBegin.GetX() - m_pntEnd.GetX()) < INACTIVEMOVE) ||
            (std::abs(m_pntBegin.GetY() - m_pntEnd.GetY()) < INACTIVEMOVE))
            return;
    }

    m_pWidget->SetEndPoint(m_pntEnd);
    if (m_bIsActive) emit m_pGraphicsScene->GetViewport()->RefreshScreen();
}

