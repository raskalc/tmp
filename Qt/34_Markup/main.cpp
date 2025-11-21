#include "markup.h"
#include <QBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QGroupBox>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QLabel>
#include <QComboBox>
#include <qt_colorbutton.h>
#include <QCheckBox>
#include <QSpinBox>

#include <last.h>

using namespace VSN;

static QSize sizeIcons = QSize(32, 32);
// ---
QToolButton* createToolButton(const QIcon& icon, QLayout* layout, bool checkable = true, const char* nameProp = nullptr, int value = 0)
{
    QToolButton* button = new QToolButton();
    button->setCheckable(checkable);
    button->setIconSize(sizeIcons);
    button->setIcon(icon);
    if (nameProp)
        button->setProperty(nameProp, QVariant(value));
    layout->addWidget(button);
    return button;
}

enum class ToolType
{
   ToolComboBox = 0,
   ToolColorButton = 1,
   ToolPushButtonWithCheckBox = 2,
   ToolSpinBox = 3,
   ToolCheckBox = 4,
   ToolSlider = 5
};


static QWidget* CreateTool(QGroupBox* groupDefault, ToolType etype, const QString& str, QVBoxLayout* vGroupD = nullptr, const QStringList& list = {}, QCheckBox** outCheckBox = nullptr)
{
    if (groupDefault) groupDefault->setTitle(str);
    QVBoxLayout* vGroupDefault = vGroupD ? vGroupD : new QVBoxLayout(groupDefault);
    if (etype == ToolType::ToolComboBox)
    {
        QHBoxLayout* hGroupsDefault = new QHBoxLayout();
        QLabel* label = new QLabel(str + ":");
        QComboBox* combo = new QComboBox();
        combo->addItems(list);
        hGroupsDefault->addWidget(label);
        hGroupsDefault->addWidget(combo);
        vGroupDefault->addLayout(hGroupsDefault);
        return combo;
    }
    else if (etype == ToolType::ToolCheckBox)
    {
        QHBoxLayout* hGroupsDefault = new QHBoxLayout();
        QCheckBox* check = new QCheckBox();
        QLabel* label = new QLabel(str);
        check->setChecked(true);
        hGroupsDefault->addWidget(check);
        hGroupsDefault->addWidget(label);
        vGroupDefault->addLayout(hGroupsDefault);
        return check;
    }
    else if (etype == ToolType::ToolColorButton)
    {
        QHBoxLayout* hGroupsDefault = new QHBoxLayout();
        QLabel* label = new QLabel(str + ":");
        QtVision::ColorButton* buttonColor = new QtVision::ColorButton();
        label->setBuddy(buttonColor);
        hGroupsDefault->addWidget(label);
        hGroupsDefault->addWidget(buttonColor);
        vGroupDefault->addLayout(hGroupsDefault);
        return buttonColor;
    }
    else if (etype == ToolType::ToolPushButtonWithCheckBox)
    {
        QHBoxLayout* hGroupsDefault = new QHBoxLayout();
        QCheckBox* check = new QCheckBox();
        QtVision::ColorButton* buttonColor = new QtVision::ColorButton();
        check->setText(str + ":");
        check->setChecked(true);
        hGroupsDefault->addWidget(check);
        hGroupsDefault->addWidget(buttonColor);
        vGroupDefault->addLayout(hGroupsDefault);
        *outCheckBox = check;
        return buttonColor;
    }
    else if (etype == ToolType::ToolSpinBox)
    {
        QHBoxLayout* hGroupsDefault = new QHBoxLayout();
        QLabel* label = new QLabel(str + ":");
        QSpinBox* spinBox = new QSpinBox();
        hGroupsDefault->addWidget(label);
        hGroupsDefault->addWidget(spinBox);
        vGroupDefault->addLayout(hGroupsDefault);
        return spinBox;
    }
    else if (etype == ToolType::ToolSlider)
    {
        QHBoxLayout* hGroupsDefault = new QHBoxLayout();
        QLabel* label = new QLabel(str + ":");
        QSlider* constantSlider = new QSlider();
        constantSlider->setMaximum(255);
        constantSlider->setValue(100);
        constantSlider->setOrientation(Qt::Horizontal);
        hGroupsDefault->addWidget(label);
        hGroupsDefault->addWidget(constantSlider);
        vGroupDefault->addLayout(hGroupsDefault);
        return constantSlider;
    }

    return nullptr;
}

/**/
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Markup");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QWidget mainWindow;
    mainWindow.setWindowTitle(QStringLiteral("Markup"));

    //QHBoxLayout* hLayout = new QHBoxLayout(&mainWindow);
    MarkerupWidget* pMarkup = new MarkerupWidget;
    pMarkup->setMinimumSize(QSize(200, 100));
    pMarkup->headToolbar(true);

    QHBoxLayout* hLayout = new QHBoxLayout(&mainWindow);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision Markup"));
    //info->setDescription(QString::fromLatin1("This example shows that you can add or remove lighting and change lighting position."));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pMarkup, &QtVision::QtOpenGLWidget::showCompanyWebSite);


    QGroupBox* groupType = new QGroupBox();
    groupType->setTitle(QStringLiteral("Geom Item"));

    QFormLayout* navigationLayout = new QFormLayout(groupType);
    navigationLayout->setContentsMargins(6, 6, 6, 6);
    navigationLayout->setSpacing(2);
    QHBoxLayout* rowLayoutNavigation = new QHBoxLayout();
    QToolButton* button = createToolButton(QIcon(":/res/Line.png"), rowLayoutNavigation, true, "Markup Item");
    QObject::connect(button, &QPushButton::clicked, pMarkup, &MarkerupWidget::LineMarkUp);
    QObject::connect(pMarkup, &MarkerupWidget::setLineChecked, button, &QToolButton::setChecked);

    button = createToolButton(QIcon(":/res/Rect.png"), rowLayoutNavigation, true, "Markup Item");
    QObject::connect(button, &QPushButton::clicked, pMarkup, &MarkerupWidget::RectMarkUp);
    QObject::connect(pMarkup, &MarkerupWidget::setRectChecked, button, &QToolButton::setChecked);

    button = createToolButton(QIcon(":/res/Circle.png"), rowLayoutNavigation, true, "Markup Item");
    QObject::connect(button, &QPushButton::clicked, pMarkup, &MarkerupWidget::CircleMarkUp);
    QObject::connect(pMarkup, &MarkerupWidget::setCirclChecked, button, &QToolButton::setChecked);

    button = createToolButton(QIcon(":/res/Ellips.png"), rowLayoutNavigation, true, "Markup Item");
    QObject::connect(button, &QPushButton::clicked, pMarkup, &MarkerupWidget::EllipsMarkUp);
    QObject::connect(pMarkup, &MarkerupWidget::setEllipsChecked, button, &QToolButton::setChecked);

    button = createToolButton(QIcon(":/res/Path.png"), rowLayoutNavigation, true, "Markup Item");
    QObject::connect(button, &QPushButton::clicked, pMarkup, &MarkerupWidget::PathMarkUp);
    QObject::connect(pMarkup, &MarkerupWidget::setPathChecked, button, &QToolButton::setChecked);

    navigationLayout->addRow(rowLayoutNavigation);

    QGroupBox* groupTool = new QGroupBox();
    groupTool->setTitle(QStringLiteral("Markup"));

    QFormLayout* toolLayout = new QFormLayout(groupTool);
    toolLayout->setContentsMargins(6, 6, 6, 6);
    toolLayout->setSpacing(2);
    QHBoxLayout* rowLayouttool = new QHBoxLayout();

    button = createToolButton(QIcon(":/res/proc_ok_32.png"), rowLayouttool, true, "Markup Item");
    QObject::connect(button, &QPushButton::released, pMarkup, &MarkerupWidget::CreateMarkUp);
    button->setEnabled(false);
    QObject::connect(pMarkup, &MarkerupWidget::setEnabledCreat, button, &QToolButton::setEnabled);

    button = createToolButton(QIcon(":/res/proc_cancel_32.png"), rowLayouttool, true, "Delete");
    QObject::connect(button, &QPushButton::released, pMarkup, &MarkerupWidget::Delete);
    QObject::connect(pMarkup, &MarkerupWidget::setEnabledDelete, button, &QToolButton::setEnabled);
    button->setEnabled(false);

    toolLayout->addRow(rowLayouttool);

    hLayout->addWidget(pMarkup, 1);
    hLayout->addLayout(vLayout);
    vLayout->addWidget(info);
    vLayout->addWidget(groupType);

    // ---Color
    QtVision::ColorButton* buttonClr = (QtVision::ColorButton*)CreateTool(nullptr, ToolType::ToolColorButton, "Markup", vLayout);
    QObject::connect(buttonClr, &QtVision::ColorButton::chooseColor, pMarkup, &MarkerupWidget::ChangeColor);
    buttonClr->SetColor(QColor(255, 0, 0));
    // ---Size
    QSpinBox* spinBox = (QSpinBox*)CreateTool(nullptr, ToolType::ToolSpinBox, "Size", vLayout);
    spinBox->setRange(1, 10);
    spinBox->setValue(5);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pMarkup, SLOT(ChangedSize(int)));

    vLayout->addWidget(groupTool);

    QTableWidget* pTabel = new QTableWidget();
    pMarkup->setTabel(pTabel);
    vLayout->addWidget(pTabel);

    QGroupBox* groupExIm = new QGroupBox();
    groupExIm->setTitle(QStringLiteral("Svg"));

    QFormLayout* exImLayout = new QFormLayout(groupExIm);
    exImLayout->setContentsMargins(6, 6, 6, 6);
    exImLayout->setSpacing(2);
    QHBoxLayout* rowLayoutExIm = new QHBoxLayout();

    button = createToolButton(QIcon(":/res/open_fromfile_32.png"), rowLayoutExIm, false, "Markup Item");
    QObject::connect(button, &QPushButton::released, pMarkup, &MarkerupWidget::ImportSVG);

    button = createToolButton(QIcon(":/res/save_file32.png"), rowLayoutExIm, false, "Markup Item");
    QObject::connect(button, &QPushButton::released, pMarkup, &MarkerupWidget::ExportSVG);
    button->setEnabled(false);
    QObject::connect(pMarkup, SIGNAL(setEnabledSaveSVG(bool)), button, SLOT(setEnabled(bool)));

    button = createToolButton(QIcon(":/res/saveasfile32x32.png"), rowLayoutExIm, false, "Markup Item");
    QObject::connect(button, &QPushButton::released, pMarkup, &MarkerupWidget::WriteInto);
    button->setEnabled(false);
    QObject::connect(pMarkup, SIGNAL(setEnabledSaveSVG(bool)), button, SLOT(setEnabled(bool)));

    exImLayout->addRow(rowLayoutExIm);
    vLayout->addWidget(groupExIm);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
