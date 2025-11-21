#include "explodesimple.h"

#include "explodewidget.h"
#include <QBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QLabel>

#include <last.h>


//-----------------------------------------------------------------------------
// 
// ---
ExplodeSimple::ExplodeSimple(ExplodeWidget* pExplodeWidget)
    : QObject(nullptr)
    , m_pExplodeWidget(pExplodeWidget)
{
}

//-----------------------------------------------------------------------------
// 
// ---
ExplodeSimple::~ExplodeSimple()
{
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::init(SceneSegment* pSegmModel)
{
    initWidgets();
    m_pSegmModel = pSegmModel;
    m_explodeDispatcher.Init("View", "_", m_pSegmModel);
    setParameter(ExplodeDispatcher::cpt_RebuildExplodeView, Variant());
}

//-----------------------------------------------------------------------------
// 
// ---
QTabWidget* ExplodeSimple::createTabWidget()
{
    m_tabWidget = new QTabWidget();
    m_tabWidget->addTab(new QWidget(), "Model");
    m_tabWidget->setDisabled(true);
    QVBoxLayout* vLayoutTab = new QVBoxLayout();
    vLayoutTab->setSizeConstraint(QLayout::SetMinimumSize);
    m_tabWidget->setLayout(vLayoutTab);
    QGroupBox* groupExplode = new QGroupBox(m_tabWidget);
    vLayoutTab->setContentsMargins(4, 24, 4, 4);
    vLayoutTab->addWidget(groupExplode);
//    groupExplode->setCheckable(true);
//    groupExplode->setChecked(true);
//    groupExplode->setTitle(QObject::tr("Explode"));
    QFormLayout* layoutExplode = new QFormLayout(groupExplode);
    layoutExplode->setSpacing(2);
    QVBoxLayout* vLayoutExplode = new QVBoxLayout();
    vLayoutExplode->setSpacing(8);
    auto pairSliderLabelExplode = createSliderWithLabel(ExplodeDispatcher::cpt_Explode, "Explode:", vLayoutExplode);
    QObject::connect(pairSliderLabelExplode.first, &QSlider::valueChanged, this, &ExplodeSimple::slidersExplodeValueChanged);
    layoutExplode->addRow(vLayoutExplode);

    auto pairSliderLabelSpeed = createSliderWithLabel(ExplodeDispatcher::cpt_Speed, "Sensitivity:", vLayoutExplode);
    QObject::connect(pairSliderLabelSpeed.first, &QSlider::valueChanged, this, &ExplodeSimple::slidersExplodeValueChanged);

    auto pairSliderLabelLevel = createSliderWithLabel(ExplodeDispatcher::cpt_TreeLevel, "Level (0-0): 0", vLayoutExplode);
    m_labelLevel = pairSliderLabelLevel.second;
    QObject::connect(pairSliderLabelLevel.first, &QSlider::valueChanged, this, &ExplodeSimple::slidersExplodeValueChanged);

    m_widgetsMap[ExplodeDispatcher::cpt_Explode] = pairSliderLabelExplode.first;
    m_widgetsMap[ExplodeDispatcher::cpt_Speed] = pairSliderLabelSpeed.first;
    m_widgetsMap[ExplodeDispatcher::cpt_TreeLevel] = pairSliderLabelLevel.first;

    return m_tabWidget;
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::initWidgets()
{
    m_tabWidget->setEnabled(true);
    m_parametersForUpdateGUI = { ExplodeDispatcher::cpt_Explode, ExplodeDispatcher::cpt_Speed, ExplodeDispatcher::cpt_TreeLevel };
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::setParameter(const ExplodeDispatcher::ControlParameterType paramType, const Variant& data)
{
    m_explodeDispatcher.SetParameter(paramType, data);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::update()
{
    for (const auto param : m_parametersForUpdateGUI)
    {
        auto iter = m_widgetsMap.find(param);
        if (iter == m_widgetsMap.end())
            continue;
        QWidget* widget = iter->second;
        ExplodeParameterValues paramValues;
        if (m_explodeDispatcher.GetParameterValues(param, paramValues) == ExplodeDispatcher::rs_Success)
            updateWidgetValues(widget, paramValues);
    }
    updateLabelText(m_labelLevel, ExplodeDispatcher::cpt_TreeLevel);
    m_pExplodeWidget->update();
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::updateWidgetValues(QWidget* wdg, const ExplodeParameterValues& paramValues)
{
    if (auto sl = dynamic_cast<QSlider*>(wdg))
    {
        const QSignalBlocker blockSignal(sl);
        sl->setRange(paramValues.GetMinimumValue(), paramValues.GetMaximumValue());
        sl->setValue(paramValues.GetCurrentValue());
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::updateLabelText(QLabel* label, const ExplodeDispatcher::ControlParameterType& param)
{
    ExplodeParameterValues paramValues;
    if (m_explodeDispatcher.GetParameterValues(param, paramValues) == ExplodeDispatcher::rs_Success)
    {
        std::string s = "Level (%i0-%i1): %i2 ";
        s.replace(s.find("%i0"), 3, std::to_string(paramValues.GetMinimumValue()));
        s.replace(s.find("%i1"), 3, std::to_string(paramValues.GetMaximumValue()));
        s.replace(s.find("%i2"), 3, std::to_string(paramValues.GetCurrentValue()));
        label->setText(s.c_str());
    }
}

std::pair<QSlider*, QLabel*> ExplodeSimple::createSliderWithLabel(const ExplodeDispatcher::ControlParameterType param, const char* labelName, QVBoxLayout* vLayout)
{
    QHBoxLayout* hLayoutSlider = new QHBoxLayout();
    QLabel* label = new QLabel(labelName);
    QSlider* slider = new QSlider();
    QFontMetrics fm(slider->font());
    QRect rcFont = fm.boundingRect('X');
    slider->setMinimumWidth(rcFont.width() * 20);
    slider->setProperty("ControlParameterType", QVariant((int)param));
    slider->setOrientation(Qt::Horizontal);
    hLayoutSlider->addWidget(label);
    hLayoutSlider->addWidget(slider);
    vLayout->addLayout(hLayoutSlider);
    return std::pair<QSlider*, QLabel*>(slider, label);
}

//-----------------------------------------------------------------------------
// 
// ---
ExplodeDispatcher::ControlParameterType ExplodeSimple::GetParameterType(const QObject* widg) const
{
    return static_cast<ExplodeDispatcher::ControlParameterType>(widg->property("ControlParameterType").toInt());
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeSimple::slidersExplodeValueChanged(const int value)
{
    setParameter(GetParameterType(sender()), value);
}
