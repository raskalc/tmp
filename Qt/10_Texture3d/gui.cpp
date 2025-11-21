#include "gui.h"
#include "texture3d.h"

#include <QGroupBox>
#include <QBoxLayout>
#include <QCheckBox>
#include <QLabel>
#include <QSlider>
#include <QTextEdit>

#include <iomanip>
#include <sstream>
#include <type_traits>

#include <last.h>

template <class T = int32_t>
class MinMaxCurValueT final
{
public:
    MinMaxCurValueT(T tMin, T tMax, T tCur)
        : m_tMin(tMin)
        , m_tMax(tMax)
        , m_tCur(tCur)
    {}
    MinMaxCurValueT(const MinMaxCurValueT&) = default;

    void SetCur(T tCur) { m_tCur = tCur; }
    std::string ToStr() const
    {
        std::stringstream ss;

        ss << std::setw(2) << "Min: " << m_tMin << "    Cur: ";
        if constexpr (std::is_same_v<T, float>)
            ss << std::setprecision(3);
        ss << m_tCur << "    Max: " << m_tMax;

        return ss.str();
    }
private:
    T m_tMin, m_tMax, m_tCur;
};

using MinMaxCurValue = MinMaxCurValueT<>;
using MinMaxCurValueF = MinMaxCurValueT<float>;

ShaderParamsTuningGUI::ShaderParamsTuningGUI(QVBoxLayout* vLayout, Texture3DLoading* textureLoading)
{
    m_pTextureLoading = textureLoading;

    auto* pGroupBox = new QGroupBox;
    pGroupBox->setTitle("ShaderParamsTuning");
    vLayout->addWidget(pGroupBox);

    m_vLayout = new QVBoxLayout(pGroupBox);

    CreateSlider_WidthSamp3D();
    CreateCheckBox_UseRayIntegration();
    CreateSlider_Alpha();
}

void ShaderParamsTuningGUI::CreateSlider_WidthSamp3D()
{
    auto* pGroupBox = new QGroupBox;
    pGroupBox->setTitle("WidthSamp3D");

    auto* vLayout = new QVBoxLayout(pGroupBox);

    constexpr int min = 0;
    constexpr int max = 4;
    constexpr int cur = 1;

    auto* pLabel = new QLabel;
    MinMaxCurValue minMaxCurValue(min, max, cur);
    pLabel->setText(minMaxCurValue.ToStr().c_str());
    vLayout->addWidget(pLabel);

    auto* pSlider = new QSlider;
    pSlider->setFocusPolicy(Qt::StrongFocus);
    pSlider->setTickPosition(QSlider::TicksBothSides);
    pSlider->setOrientation(Qt::Horizontal);
    pSlider->setMinimum(min);
    pSlider->setMaximum(max);
    pSlider->setValue(cur);

    QObject::connect(pSlider, &QSlider::valueChanged, [pSlider, this, pLabel, min, max]()
    {
        const int32_t iValue = pSlider->value();
        MinMaxCurValue minMaxCurValue(min, max, iValue);
        m_pTextureLoading->SetWidthSamp3D(iValue);
        pLabel->setText(minMaxCurValue.ToStr().c_str());
    });

    vLayout->addWidget(pSlider);

    m_vLayout->addWidget(pGroupBox);
}

void ShaderParamsTuningGUI::CreateCheckBox_UseRayIntegration()
{
    auto* pCheckBox = new QCheckBox;
    pCheckBox->setText("UseRayIntegration");
    pCheckBox->setChecked(true);

    QObject::connect(pCheckBox, &QCheckBox::stateChanged, [pCheckBox, this]()
    {
        const bool bChecked = Qt::CheckState::Checked == pCheckBox->checkState();
        m_pTextureLoading->SetUseRayIntegration(bChecked);
    });

    m_vLayout->addWidget(pCheckBox);
}

void ShaderParamsTuningGUI::CreateSlider_Alpha()
{
    auto* pGroupBox = new QGroupBox;
    pGroupBox->setTitle("Alpha");

    auto* vLayout = new QVBoxLayout(pGroupBox);

    constexpr int32_t min = 0;
    constexpr int32_t max = 100;
    constexpr int32_t cur = 1;
    constexpr float fStep = 1.0f / static_cast<float>(max);

    auto* pLabel_Alpha = new QLabel;
    MinMaxCurValueF minMaxCurValue(0.0f, 1.0f, fStep);
    pLabel_Alpha->setText(minMaxCurValue.ToStr().c_str());
    vLayout->addWidget(pLabel_Alpha);

    auto* pSlider_Alpha = new QSlider;
    pSlider_Alpha->setFocusPolicy(Qt::StrongFocus);
    pSlider_Alpha->setTickPosition(QSlider::TicksBothSides);
    pSlider_Alpha->setOrientation(Qt::Horizontal);
    pSlider_Alpha->setMinimum(min);
    pSlider_Alpha->setMaximum(max);
    pSlider_Alpha->setValue(cur);

    QObject::connect(pSlider_Alpha, &QSlider::valueChanged, [pSlider_Alpha, this, pLabel_Alpha, min, max, fStep]()
    {
        const int32_t iValue = pSlider_Alpha->value();
        const float fAlpha = iValue * fStep;
        MinMaxCurValueF minMaxCurValue(0.0f, 1.0f, fAlpha);
        m_pTextureLoading->SetAlpha(fAlpha);
        pLabel_Alpha->setText(minMaxCurValue.ToStr().c_str());
    });

    vLayout->addWidget(pSlider_Alpha);

    m_vLayout->addWidget(pGroupBox);
}
