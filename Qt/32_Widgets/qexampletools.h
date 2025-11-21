#pragma once
#include <functional>

#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QToolButton>
#include <QColorDialog>
#include <QStyleOption>
#include <QPainter>
#include <QComboBox>

#include "vsn_color.h"



class QtColorButton : public QPushButton
{
    Q_OBJECT
public:
    QtColorButton(VSN::Color color, QWidget * parent = nullptr)
        : QPushButton(parent)
        , m_value(color)
    {
        connect(this, SIGNAL(released()), this, SLOT(evPressButton()));
    }

    VSN::Color value() const { return m_value; }
    void  setValue(VSN::Color color) { m_value = color; }

signals:
    void chooseColor(VSN::Color);

private slots:
    void evPressButton()
    {
        QColor color(m_value.GetRed(), m_value.GetGreen(), m_value.GetBlue());
        QColor newCol = QColorDialog::getColor(color, this);
        VSN::Color value(newCol.red(), newCol.green(), newCol.blue());
        if (newCol.isValid() /*&& value != m_value*/)
        {
            m_value = value;
            emit chooseColor(m_value);
        }
    }

    virtual void paintEvent(QPaintEvent* ev) override
    {
        VSN_UNUSED(ev);
        QPainter p(this);
        QStyleOptionButton option;
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
        option.init(this);
#else
        option.initFrom(this);
#endif
        option.rect = rect();
        style()->drawControl(QStyle::CE_PushButton, &option, &p, this);
        p.fillRect(option.rect.adjusted(8, 8, -8, -8), QColor(m_value.GetRed(),m_value.GetGreen(),m_value.GetBlue()));
        p.drawRect(option.rect.adjusted(8, 8, -8, -8));
    }
private:
    VSN::Color m_value;
};



class ExampleWidget : public QWidget
{
public:
    ExampleWidget( QString name, QWidget * viewWidget)
    {
        QHBoxLayout* left = new QHBoxLayout(this);
        m_rightPanel = new QVBoxLayout();
        m_rightPanel->setAlignment(Qt::AlignTop);

        left->addWidget(viewWidget, 1);
        left->addLayout(m_rightPanel);  
        left->setContentsMargins(0, 0, 0, 0); // setMargin(0);
        m_rightPanel->setContentsMargins(8, 8, 8, 8); // setMargin(8);

        QCommandLinkButton* info = new QCommandLinkButton();
        info->setText(name);
        info->setIconSize(QSize(0, 0));

        m_rightPanel->addWidget(info);
        viewWidget->setMinimumSize({ 640,480 });
    }

    // ---
    QLabel* label(const QString& str)
    {
        QLabel* labelKey = new QLabel(str);

        if (getLayout())
            getLayout()->addWidget(labelKey);

        return labelKey;
    }

    QDoubleSpinBox* spinbox(const QString& str, double value)
    {
        QDoubleSpinBox* lineEdit = new QDoubleSpinBox();

        if(getLayout())
            getLayout()->addLayout(labelBox(str, lineEdit, m_strMaxWidth));

        lineEdit->setValue(value);

        return lineEdit;
    }

    QDoubleSpinBox* spinbox(const QString& str, double value, double minRange, double maxRange, double step)
    {
        auto box = spinbox(str, value);

        box->setRange(minRange, maxRange);
        box->setSingleStep(step);

        return box;
    }

    QtColorButton * colorButton(const QString& str, VSN::Color value)
    {
        QtColorButton * button = new QtColorButton(value);

        if (getLayout())
            getLayout()->addLayout(labelBox(str, button, m_strMaxWidth));

        return button;
    }

    QComboBox * comboBox(const QString& str, const QStringList & list )
    {
        QComboBox * box = new QComboBox(this);
        box->addItems(list);

        if (getLayout())
            getLayout()->addLayout(labelBox(str, box, m_strMaxWidth));

        return box;
    }

    QToolButton * toolButton(const QString& str, const QIcon& icon, bool checkable = false)
    {
        QToolButton* button = new QToolButton(this);
        button->setCheckable(checkable);
        button->setIconSize(QSize(18, 18));
        button->setIcon(icon);
        button->setToolTip(str);

        if (getLayout())
            getLayout()->addLayout(labelBox(str, button, m_strMaxWidth));

        return button;
    }


    std::vector<QToolButton*> toolButtons(const QString & str, std::vector<const QIcon*> icons )
    {       
        std::vector<QToolButton*> buttons;

        QHBoxLayout* groupButtons = new QHBoxLayout();
        groupButtons->setContentsMargins(0, 0, 0, 0); // setMargin(0);
        QWidget * widget = new QWidget(this);

        for (auto el : icons)
        {
            QToolButton* button = new QToolButton(widget);
            groupButtons->addWidget(button);
            button->setIconSize(QSize(18, 18));
            button->setIcon(*el);
            buttons.push_back(button);
        }

        groupButtons->setAlignment(Qt::AlignRight);

        widget->setLayout(groupButtons);

        if (getLayout())
            getLayout()->addLayout(labelBox(str, widget, m_strMaxWidth));

        return buttons;
    }

    QGroupBox* group(const QString& str, std::function<void(ExampleWidget*)> func)
    {
        if (func && getLayout())
        {
            QGroupBox* group = new QGroupBox(this);
            group->setTitle(str);

            m_layouts.push_back(new QVBoxLayout(group));
            func(this);
            m_layouts.pop_back();

            getLayout()->addWidget(group);

            return group;
        }

        return nullptr;
    }

private:

    QHBoxLayout * labelBox( const QString& str, QWidget * widget, int strMaxWidth = -1)
    {
        QLabel* labelKey = new QLabel(str);
        labelKey->setBuddy(widget);

        if (strMaxWidth > -1)
            labelKey->setMinimumWidth(strMaxWidth);

        QHBoxLayout* hGroupLayout = new QHBoxLayout();
        hGroupLayout->addWidget(labelKey);
        hGroupLayout->addWidget(widget);

        return hGroupLayout;
    }

    QVBoxLayout * getLayout()
    {
        if (m_layouts.empty())
            return m_rightPanel;

        return m_layouts.back();
    }


    int           m_strMaxWidth = -1;
    QVBoxLayout * m_rightPanel = nullptr;
    std::list<QVBoxLayout*> m_layouts;
};