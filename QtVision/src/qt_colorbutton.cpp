#include <qt_colorbutton.h>
#include <QPainter>
#include <QColorDialog>
#include <QStyleOptionButton>
#include <last.h>

namespace VSN {

namespace QtVision {

/* ColorButton */
ColorButton::ColorButton(QWidget* pParent, QColor color)
    : QPushButton(pParent)
    , m_selectColor(color)
{
    connect(this, SIGNAL(released()), this, SLOT(chooseOtherColor()));
}

//-----------------------------------------------------------------------------
// 
// ---
ColorButton::~ColorButton()
{
}

//-----------------------------------------------------------------------------
// 
// ---
QColor ColorButton::GetColor() const
{ return m_selectColor; }

//-----------------------------------------------------------------------------
// 
// ---
void ColorButton::SetColor(const QColor& color)
{
    if (!color.isValid() || m_selectColor == color)
        return;
    m_selectColor = color;
    emit chooseColor(m_selectColor);
}

//-----------------------------------------------------------------------------
// 
// ---
void ColorButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    QStyleOptionButton option;
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
    option.init(this);
#else
    option.initFrom(this);
#endif
    option.rect = this->rect();
    this->style()->drawControl(QStyle::CE_PushButton, &option, &p, this);
    QColor clr = m_selectColor;
    if (!(option.state & QStyle::State_Enabled))
        clr = option.palette.color(QPalette::Disabled, QPalette::Button);
    p.fillRect(option.rect.adjusted(8, 8, -8, -8), clr);
    p.drawRect(option.rect.adjusted(8, 8, -8, -8));
}

//-----------------------------------------------------------------------------
// 
// ---
void ColorButton::chooseOtherColor()
{ SetColor(QColorDialog::getColor(m_selectColor, this)); }

} // namespace QtVision
} // namespace VSN
