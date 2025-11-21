#include "triadgeometry.h"
#include <QLabel>
#include <QCommandLinkButton>
#include <vsn_segmentfeatures.h>
#include <last.h>

using namespace VSN;
using namespace Experiment;

// TriadGeometryWidget
//-----------------------------------------------------------------------------
// 
// ---
TriadGeometryWidget::TriadGeometryWidget(QWidget* pParent)
    : QtVision::QtOpenGLSceneWidget(pParent)
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
{
    createScene();
    QtVision::createProcessesCameraControls(graphicsEngine());
    setMinimumSize(100, 100);
}

//-----------------------------------------------------------------------------
// 
// ---
Experiment::TriadRep* TriadGeometryWidget::getTriad()
{ return m_triad; }

//-----------------------------------------------------------------------------
// 
// ---
void TriadGeometryWidget::createScene()
{
    SceneSegment* pRootSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pRootSegment != nullptr);
    m_triad = GeometryFactory::Instance()->CreateTriad(TriadRep::Volume);
    SceneSegment* pSceneSegment = new SceneSegment(m_triad, pRootSegment);
    VSN_UNUSED(pSceneSegment);
//    pSceneSegment->AddFeature(new Features::NoScalable());
}

//-----------------------------------------------------------------------------
// 
// ---
void TriadGeometryWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 300.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);

    ObjectPickSelection* pPickSelection = objectPickSelection();
    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(pPickSelection);
    m_ptrSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    m_ptrSelectManager->SetDynamicHighlighting(true);

    m_ptrSelectManager->SetFaceSelectionEnabled(true);
    m_ptrSelectManager->SetEdgeSelectionEnabled(false);
    m_ptrSelectManager->SetVertexSelectionEnabled(false);
    m_ptrSelectManager->SetBodySelectionEnabled(false);

    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
}

//-----------------------------------------------------------------------------
// 
// ---
inline const QString StyleString(TriadRep::TriadStyle style)
{ return style == TriadRep::TriadStyle::Flat ? "Flat" : "Volume"; }

//-----------------------------------------------------------------------------
// 
// ---
inline const QString OrientationString(TriadRep::Orientation orientation)
{ return orientation == TriadRep::Orientation::Left ? "Left" : "Right"; }

// TriadControls
//-----------------------------------------------------------------------------
// 
// ---
TriadControls::TriadControls(Experiment::TriadRep& triad)
    : m_triad(triad)
{
    createControls();
}

//-----------------------------------------------------------------------------
// 
// ---
void TriadControls::updateTriad()
{
    auto style = m_buttonVolumeStyle->isChecked() ? TriadRep::TriadStyle::Volume : TriadRep::TriadStyle::Flat;
    m_buttonVolumeStyle->setText(StyleString(style));
    m_triad.SetTriadStyle(style);

    int maskAxisX = m_buttonAxisX->isChecked() ? TriadRep::TriadElement::AxisX : 0;
    int maskAxisY = m_buttonAxisY->isChecked() ? TriadRep::TriadElement::AxisY : 0;
    int maskAxisZ = m_buttonAxisZ->isChecked() ? TriadRep::TriadElement::AxisZ : 0;
    int maskOriginBall = m_buttonOriginBall->isChecked() ? TriadRep::TriadElement::OriginBall : 0;
    m_triad.SetTriadElements(maskAxisX | maskAxisY | maskAxisZ | maskOriginBall);

    auto orientation = m_buttonOrientation->isChecked() ? TriadRep::Orientation::Left : TriadRep::Orientation::Right;
    m_buttonOrientation->setText(OrientationString(orientation));
    m_triad.SetOrientation(orientation);

    int maskLabelAxisX = m_buttonAxisLabelX->isChecked() ? TriadRep::TriadElement::AxisX : 0;
    int maskLabelAxisY = m_buttonAxisLabelY->isChecked() ? TriadRep::TriadElement::AxisY : 0;
    int maskLabelAxisZ = m_buttonAxisLabelZ->isChecked() ? TriadRep::TriadElement::AxisZ : 0;
    m_triad.SetVisibleAxisLabels(maskLabelAxisX | maskLabelAxisY | maskLabelAxisZ);

    if (int colorH = m_sliderAxisXColor->value())
    {
        QColor color = QColor::fromHsv(colorH, 255, 255).toRgb();
        m_triad.SetElementsColor(TriadRep::TriadElement::AxisX, Color(color.red(), color.green(), color.blue()));
    }

    if (int colorH = m_sliderAxisYColor->value())
    {
        QColor color = QColor::fromHsv(colorH, 255, 255).toRgb();
        m_triad.SetElementsColor(TriadRep::TriadElement::AxisY, Color(color.red(), color.green(), color.blue()));
    }

    if (int colorH = m_sliderAxisZColor->value())
    {
        QColor color = QColor::fromHsv(colorH, 255, 255).toRgb();
        m_triad.SetElementsColor(TriadRep::TriadElement::AxisZ, Color(color.red(), color.green(), color.blue()));
    }

    if (int colorH = m_sliderBallColor->value())
    {
        QColor color = QColor::fromHsv(colorH, 255, 255).toRgb();
        m_triad.SetElementsColor(TriadRep::TriadElement::OriginBall, Color(color.red(), color.green(), color.blue()));
    }

    float flatCoeff = m_triad.GetTriadStyle() == TriadRep::TriadStyle::Flat ? 0.5 : 1.0;
    m_triad.SetAxisesLineLength(m_sliderAxisLength->value(), TriadRep::TriadElement::AxisX);
    m_triad.SetAxisesLineRadius(m_sliderAxisRadius->value() / static_cast<float>(m_toFloatCoef), TriadRep::TriadElement::AxisX);
    m_triad.SetAxisesHeadLength(m_sliderHeadLength->value() * flatCoeff / static_cast<float>(m_toFloatCoef), TriadRep::TriadElement::AxisX);
    m_triad.SetAxisesHeadRadius(m_sliderHeadRadius->value() * flatCoeff / static_cast<float>(m_toFloatCoef), TriadRep::TriadElement::AxisX);
    m_triad.SetOriginBallRadius(m_sliderBallRadius->value() / static_cast<float>(m_toFloatCoef));
    m_triad.SetAxisLabelsScale(m_sliderLabelScale->value() / static_cast<float>(m_toFloatCoef), TriadRep::TriadElement::AxisX);

    emit triadChanged();
}

//-----------------------------------------------------------------------------
// 
// ---
QPushButton* TriadControls::createCheckableButton(const QString& text, bool initValue)
{
    auto newButton = new QPushButton;
    newButton->setCheckable(true);
    newButton->setChecked(initValue);
    newButton->setText(text);
    const int buttonHeight = 35;
    newButton->setFixedHeight(buttonHeight);
    QObject::connect(newButton, SIGNAL(clicked()), this, SLOT(updateTriad()));

    return newButton;
}

//-----------------------------------------------------------------------------
// 
// ---
QHBoxLayout* TriadControls::createSlider(QSlider*& pSlider, const QString& text, int minValue, int maxValue, int initValue)
{
    pSlider = new QSlider(Qt::Orientation::Horizontal);
    pSlider->setMinimum(minValue);
    pSlider->setMaximum(maxValue);
    pSlider->setValue(initValue);
    const int sliderHeight = 25;
    pSlider->setFixedHeight(sliderHeight);
    QObject::connect(pSlider, SIGNAL(valueChanged(int)), this, SLOT(updateTriad()));

    auto sliderLayout = new QHBoxLayout;
    sliderLayout->addWidget(new QLabel(text));
    sliderLayout->addWidget(pSlider);

    return sliderLayout;
}

//-----------------------------------------------------------------------------
// 
// ---
QGroupBox* TriadControls::createSeparator(const QString& text)
{
    QGroupBox* pSeparator = new QGroupBox;
    pSeparator->setTitle(text);
    pSeparator->setFlat(true);
    return pSeparator;
}

//-----------------------------------------------------------------------------
// 
// ---
void TriadControls::createControls()
{
    setAlignment(Qt::AlignTop);

    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision triad geometry"));
    info->setDescription(QString::fromLatin1("This example shows triad geometry."));
    info->setIconSize(QSize(0, 0));
    addWidget(info);

    addWidget(createSeparator(QStringLiteral("Style:")));

    m_buttonVolumeStyle = createCheckableButton(StyleString(m_triad.GetTriadStyle()), m_triad.GetTriadStyle() == TriadRep::Volume);
    addWidget(m_buttonVolumeStyle);

    addWidget(createSeparator(QStringLiteral("Elements:")));

    QHBoxLayout* hLayoutAxises = new QHBoxLayout;

    m_buttonAxisX = createCheckableButton(QStringLiteral("X"), m_triad.GetTriadElements().CheckFlag(TriadRep::AxisX));
    hLayoutAxises->addWidget(m_buttonAxisX);
    m_buttonAxisY = createCheckableButton(QStringLiteral("Y"), m_triad.GetTriadElements().CheckFlag(TriadRep::AxisY));
    hLayoutAxises->addWidget(m_buttonAxisY);
    m_buttonAxisZ = createCheckableButton(QStringLiteral("Z"), m_triad.GetTriadElements().CheckFlag(TriadRep::AxisZ));
    hLayoutAxises->addWidget(m_buttonAxisZ);
    m_buttonOriginBall = createCheckableButton(QStringLiteral("Origin ball"), m_triad.GetTriadElements().CheckFlag(TriadRep::OriginBall));
    hLayoutAxises->addWidget(m_buttonOriginBall);

    addLayout(hLayoutAxises);

    addWidget(createSeparator(QStringLiteral("Orientation:")));

    m_buttonOrientation = createCheckableButton(OrientationString(m_triad.GetOrientation()), m_triad.GetOrientation() == TriadRep::Left);
    addWidget(m_buttonOrientation);

    addWidget(createSeparator(QStringLiteral("Labels:")));

    QHBoxLayout* hLayoutLabels = new QHBoxLayout;

    m_buttonAxisLabelX = createCheckableButton(QStringLiteral("X"), m_triad.GetVisibleAxisLabels().CheckFlag(TriadRep::AxisX));
    hLayoutLabels->addWidget(m_buttonAxisLabelX);
    m_buttonAxisLabelY = createCheckableButton(QStringLiteral("Y"), m_triad.GetVisibleAxisLabels().CheckFlag(TriadRep::AxisY));
    hLayoutLabels->addWidget(m_buttonAxisLabelY);
    m_buttonAxisLabelZ = createCheckableButton(QStringLiteral("Z"), m_triad.GetVisibleAxisLabels().CheckFlag(TriadRep::AxisZ));
    hLayoutLabels->addWidget(m_buttonAxisLabelZ);

    addLayout(hLayoutLabels);

    addWidget(createSeparator(QStringLiteral("Colors:")));

    QHBoxLayout* hSliderLayout = nullptr;
    const int maxColorHue = 360 - 1;

    hSliderLayout = createSlider(m_sliderAxisXColor, QStringLiteral("X: "), 0, maxColorHue, 0);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderAxisYColor, QStringLiteral("Y: "), 0, maxColorHue, 0);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderAxisZColor, QStringLiteral("Z: "), 0, maxColorHue, 0);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderBallColor, QStringLiteral("Origin ball: "), 0, maxColorHue, 0);
    addLayout(hSliderLayout);

    addWidget(createSeparator(QStringLiteral("Sizes:")));

    hSliderLayout = createSlider(m_sliderAxisLength, QStringLiteral("Axis length: "), 10, 100, m_triad.GetAxisLineLength(TriadRep::AxisX));
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderAxisRadius, QStringLiteral("Axis radius: "), 1 * m_toFloatCoef, 5 * m_toFloatCoef, m_triad.GetAxisLineRadius(TriadRep::AxisX) * m_toFloatCoef);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderHeadLength, QStringLiteral("Head length: "), 1 * m_toFloatCoef, 25 * m_toFloatCoef, m_triad.GetAxisHeadLength(TriadRep::AxisX) * m_toFloatCoef);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderHeadRadius, QStringLiteral("Head radius: "), 1 * m_toFloatCoef, 5 * m_toFloatCoef, m_triad.GetAxisHeadRadius(TriadRep::AxisX) * m_toFloatCoef);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderBallRadius, QStringLiteral("Ball radius: "), 1 * m_toFloatCoef, 10 * m_toFloatCoef, m_triad.GetOriginBallRadius() * m_toFloatCoef);
    addLayout(hSliderLayout);
    hSliderLayout = createSlider(m_sliderLabelScale, QStringLiteral("Label scale: "), m_toFloatCoef * 1 / 10, 10 * m_toFloatCoef, m_triad.GetAxisLabelScale(TriadRep::TriadElement::AxisX) * m_toFloatCoef);
    addLayout(hSliderLayout);
}
