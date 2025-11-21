#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <qlabel.h>
#include <qlineedit.h>
#include <QDoubleSpinBox>
#include <QCommandLinkButton>
#include <QComboBox>
#include <QCheckBox>
#include "specialhotpointwidget.h"
#include "specialplacementwidget.h"
#include "specialrectanglewidget.h"
#include "specialgravitypointwidget.h"
#include <qmainwindow.h>
#include <qt_colorbutton.h>
#include <last.h>

static QtVision::ColorButton* pBtnClrHighlightHotPoint = nullptr;
static QtVision::ColorButton* pBtnClrHighlightPlacment = nullptr;
static QtVision::ColorButton* pBtnClrSphereGravityPoint = nullptr;

enum class ToolType
{
   ToolComboBox = 0,
   ToolColorButton = 1,
   ToolPushButtonWithCheckBox = 2,
   ToolSpinBox = 3,
   ToolCheckBox = 4,
   ToolSlider = 5
};

// ---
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

// ---
QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, bool readOnly)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str + ":");
    QLineEdit* lineEdit = new QLineEdit();
    lineEdit->setReadOnly(readOnly);
    labelKey->setBuddy(lineEdit);
    hGroupLayout->addWidget(labelKey);
    hGroupLayout->addWidget(lineEdit);
    if (vGroupLayout)
        vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
}

// ---
static void InitHotPoint(QWidget* widget, QVBoxLayout* vLayout, SpecialHotPointWidget* pHotPoint, QTabWidget& tabWidget)
{
    // ---Type
    QComboBox* combo = (QComboBox*)CreateTool(nullptr, ToolType::ToolComboBox, "Type", vLayout, { "Sphera", "Rect" });
    QObject::connect(combo, SIGNAL(activated(int)), pHotPoint, SLOT(UpdateType(int)));

    // ---Locator
    combo = (QComboBox*)CreateTool(nullptr, ToolType::ToolComboBox, "Locator", vLayout, { "Space", "Curv", "Surface", "None" });
    QObject::connect(combo, SIGNAL(activated(int)), pHotPoint, SLOT(UpdateScene(int)));

    // ---Size
    QSpinBox* spinBox = (QSpinBox*)CreateTool(nullptr, ToolType::ToolSpinBox, "Size", vLayout);
    spinBox->setRange(5, 20);
    spinBox->setValue(10);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pHotPoint, SLOT(ChangedSize(int)));

    // ---Color
    QtVision::ColorButton* button = (QtVision::ColorButton*)CreateTool(nullptr, ToolType::ToolColorButton, "Widget", vLayout);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pHotPoint, &SpecialHotPointWidget::ChangeColor);
    button->SetColor(QColor(10, 141, 211));

    QCheckBox* checkBox = nullptr;
    button = (QtVision::ColorButton*)CreateTool(nullptr, ToolType::ToolPushButtonWithCheckBox, "Highlight", vLayout, {}, &checkBox);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pHotPoint, &SpecialHotPointWidget::ChangeHightLight);
    QObject::connect(checkBox, &QCheckBox::clicked, pHotPoint, &SpecialHotPointWidget::SetChecked);
    button->SetColor(QColor(255, 215, 0));
    pBtnClrHighlightHotPoint = button;

    // ---Coordinates
    QGroupBox* groupCoords = new QGroupBox(widget);
    groupCoords->setTitle(QStringLiteral("Origin"));
    QVBoxLayout* convertLayout = new QVBoxLayout(groupCoords);
    convertLayout->setContentsMargins(6, 6, 6, 6);
    convertLayout->setSpacing(4);
    QLineEdit* xConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("X"), true);
    QObject::connect(pHotPoint, SIGNAL(valueConvertXChanged(const QString&)), xConvertEdit, SLOT(setText(const QString&)));
    QLineEdit* yConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Y"), true);
    QObject::connect(pHotPoint, SIGNAL(valueConvertYChanged(const QString&)), yConvertEdit, SLOT(setText(const QString&)));
    QLineEdit* zConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Z"), true);
    QObject::connect(pHotPoint, SIGNAL(valueConvertZChanged(const QString&)), zConvertEdit, SLOT(setText(const QString&)));

    QObject::connect(checkBox, (void (QCheckBox::*)(bool)) & QCheckBox::clicked, [&](bool checked)
        {
            pBtnClrHighlightHotPoint->setEnabled(checked);
        });

    // add
    vLayout->addWidget(groupCoords);
    tabWidget.addTab(widget, "HotPoint Widget");
}

// ---
static void InitPlacment(QWidget* widget, QVBoxLayout* vLayout, SpecialPlacementWidget* pPlacment, QTabWidget& tabWidget)
{
    // ---Type
    QGroupBox* groupCheck = new QGroupBox(widget);
    QVBoxLayout* vcheckLayout = new QVBoxLayout(groupCheck);
    QCheckBox* chekAut  = (QCheckBox*)CreateTool(groupCheck, ToolType::ToolCheckBox, "Origin", vcheckLayout);
    QObject::connect(chekAut, &QCheckBox::stateChanged, pPlacment, &SpecialPlacementWidget::enableChangedO);
    chekAut = (QCheckBox*)CreateTool(groupCheck, ToolType::ToolCheckBox, "X Axis", vcheckLayout);
    QObject::connect(chekAut, &QCheckBox::stateChanged, pPlacment, &SpecialPlacementWidget::enableChangedX);
    chekAut = (QCheckBox*)CreateTool(groupCheck, ToolType::ToolCheckBox, "Y Axis", vcheckLayout);
    QObject::connect(chekAut, &QCheckBox::stateChanged, pPlacment, &SpecialPlacementWidget::enableChangedY);
    QObject::connect(pPlacment, SIGNAL(valueChangedState(bool)), chekAut, SLOT(setEnabled(bool)));
    chekAut = (QCheckBox*)CreateTool(groupCheck, ToolType::ToolCheckBox, "Z Axis", vcheckLayout);
    QObject::connect(chekAut, &QCheckBox::stateChanged, pPlacment, &SpecialPlacementWidget::enableChangedZ);
    QObject::connect(pPlacment, SIGNAL(valueChangedState(bool)), chekAut, SLOT(setEnabled(bool)));
    groupCheck->setTitle(QStringLiteral("Components"));

    // ---Locator
    QComboBox* combo = (QComboBox*)CreateTool(nullptr, ToolType::ToolComboBox ,"Locator", vLayout, { "Space", "Curv"});
    QObject::connect(combo, SIGNAL(activated(int)), pPlacment, SLOT(UpdateScene(int)));

    // ---Color
    QGroupBox* groupBtnColor = new QGroupBox(widget);
    QVBoxLayout* vGroupDefault =  new QVBoxLayout(groupBtnColor);
    QtVision::ColorButton* button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Origin", vGroupDefault);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pPlacment, &SpecialPlacementWidget::ChangeColorO);
    button->SetColor(QColor(125, 125, 0));

    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "X", vGroupDefault);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pPlacment, &SpecialPlacementWidget::ChangeColorX);
    button->SetColor(QColor(200, 0, 0));

    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Y", vGroupDefault);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pPlacment, &SpecialPlacementWidget::ChangeColorY);
    button->SetColor(QColor(0, 200, 0));

    QObject::connect(pPlacment, SIGNAL(valueChangedState(bool)), button, SLOT(setEnabled(bool)));
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Z", vGroupDefault);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pPlacment, &SpecialPlacementWidget::ChangeColorZ);
    QObject::connect(pPlacment, SIGNAL(valueChangedState(bool)), button, SLOT(setEnabled(bool)));
    button->SetColor(QColor(0, 0, 200));

    QCheckBox* checkBox = nullptr;
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolPushButtonWithCheckBox, "Highlight", vGroupDefault, {}, &checkBox);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pPlacment, &SpecialPlacementWidget::ChangeHightLight);
    QObject::connect(checkBox, &QCheckBox::clicked, pPlacment, &SpecialPlacementWidget::SetChecked);
    button->SetColor(QColor(255, 215, 0));
    pBtnClrHighlightPlacment = button;
    groupBtnColor->setTitle(QStringLiteral("Color"));

    // ---Size
    QGroupBox* groupSpinSize = new QGroupBox(widget);
    QVBoxLayout* vGroupSpinSize  =  new QVBoxLayout(groupSpinSize);
    QSpinBox* spinBox = (QSpinBox*)CreateTool(groupSpinSize, ToolType::ToolSpinBox, "Original",vGroupSpinSize);
    spinBox->setRange(5, 10);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pPlacment, SLOT(ChangedRadiusOrg(int)));
    spinBox = (QSpinBox*)CreateTool(groupSpinSize, ToolType::ToolSpinBox, "X",vGroupSpinSize);
    spinBox->setRange(20, 80);
    spinBox->setValue(56);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pPlacment, SLOT(ChangedLengthX(int)));
    QObject::connect(pPlacment, SIGNAL(valueChangedLength(int)), spinBox, SLOT(setValue(int)));
    spinBox = (QSpinBox*)CreateTool(groupSpinSize, ToolType::ToolSpinBox, "Y",vGroupSpinSize);
    spinBox->setRange(20, 80);
    spinBox->setValue(56);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pPlacment, SLOT(ChangedLengthY(int)));
    QObject::connect(pPlacment, SIGNAL(valueChangedState(bool)), spinBox, SLOT(setEnabled(bool)));
    spinBox = (QSpinBox*)CreateTool(groupSpinSize, ToolType::ToolSpinBox, "Z",vGroupSpinSize);
    spinBox->setRange(20, 80);
    spinBox->setValue(56);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pPlacment, SLOT(ChangedLengthZ(int)));
    QObject::connect(pPlacment, SIGNAL(valueChangedState(bool)), spinBox, SLOT(setEnabled(bool)));
    groupSpinSize->setTitle(QStringLiteral("Size"));

    // ---Coordinates
    QGroupBox* groupCoords = new QGroupBox(widget);
    groupCoords->setTitle(QStringLiteral("Origin"));
    QVBoxLayout* convertLayout = new QVBoxLayout(groupCoords);
    convertLayout->setContentsMargins(6, 6, 6, 6);
    convertLayout->setSpacing(4);
    QLineEdit* xConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("X"), true);
    QObject::connect(pPlacment, SIGNAL(valueConvertXChanged(const QString&)), xConvertEdit, SLOT(setText(const QString&)));
    QLineEdit* yConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Y"), true);
    QObject::connect(pPlacment, SIGNAL(valueConvertYChanged(const QString&)), yConvertEdit, SLOT(setText(const QString&)));
    QLineEdit* zConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Z"), true);
    QObject::connect(pPlacment, SIGNAL(valueConvertZChanged(const QString&)), zConvertEdit, SLOT(setText(const QString&)));

    QObject::connect(checkBox, (void (QCheckBox::*)(bool)) &QCheckBox::clicked, [&](bool checked)
        {
            pBtnClrHighlightPlacment->setEnabled(checked);
        });

    // add
    vLayout->addWidget(groupCheck);
    vLayout->addWidget(groupBtnColor);
    vLayout->addWidget(groupSpinSize);
    vLayout->addWidget(groupCoords);
    tabWidget.addTab(widget, "Placment Widget");
}

// ---
static void InitRectangle(QWidget* widget, QVBoxLayout* vLayout, SpecialRectangleWidget* pRectangle, QTabWidget& tabWidget)
{
    // ---Type
    QCheckBox* chekAut  = (QCheckBox*)CreateTool(nullptr, ToolType::ToolCheckBox, "Visible cross", vLayout);
    QObject::connect(chekAut, &QCheckBox::stateChanged, pRectangle, &SpecialRectangleWidget::EnableChangedCross);

    // ---Color
    QGroupBox* groupBtnColor = new QGroupBox(widget);
    QVBoxLayout* vGroupDefault =  new QVBoxLayout(groupBtnColor);
    QtVision::ColorButton* button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Fill", vGroupDefault);
    button->SetColor(QColor(0, 148, 255));

    QObject::connect(button, &QtVision::ColorButton::chooseColor, pRectangle, &SpecialRectangleWidget::ChangeColorFill);
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Border", vGroupDefault);
    button->SetColor(QColor(0, 148, 255));

    QObject::connect(button, &QtVision::ColorButton::chooseColor, pRectangle, &SpecialRectangleWidget::ChangeColorBorder);
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Cross", vGroupDefault);
    button->SetColor(QColor(0, 148, 255));

    QObject::connect(button, &QtVision::ColorButton::chooseColor, pRectangle, &SpecialRectangleWidget::ChangeColorCross);
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Fill reverse", vGroupDefault);
    button->SetColor(QColor(0, 255, 0));

    QObject::connect(button, &QtVision::ColorButton::chooseColor, pRectangle, &SpecialRectangleWidget::ChangeColorFillReverse);
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Border reverse", vGroupDefault);
    button->SetColor(QColor(0, 255, 0));

    QObject::connect(button, &QtVision::ColorButton::chooseColor, pRectangle, &SpecialRectangleWidget::ChangeColorBorderReverse);
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Reverse cross", vGroupDefault);
    button->SetColor(QColor(0, 255, 0));

    QObject::connect(button, &QtVision::ColorButton::chooseColor, pRectangle, &SpecialRectangleWidget::ChangeColorCrossReverse);
    QSlider* constantSlider = (QSlider*)CreateTool(groupBtnColor, ToolType::ToolSlider, "Fill alpha", vGroupDefault);
    QObject::connect(constantSlider, SIGNAL(valueChanged(int)), pRectangle, SLOT(changedColorFillAlpha(int)));
    constantSlider = (QSlider*)CreateTool(groupBtnColor, ToolType::ToolSlider, "Fill reverse alpha", vGroupDefault);
    QObject::connect(constantSlider, SIGNAL(valueChanged(int)), pRectangle, SLOT(changedColorFillReverseAlpha(int)));
    QSpinBox* spinBox = (QSpinBox*)CreateTool(nullptr, ToolType::ToolSpinBox, "Width", vLayout);
    spinBox->setRange(1, 10);
    spinBox->setValue(1);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pRectangle, SLOT(changedWidthBorder(int)));
    groupBtnColor->setTitle(QStringLiteral("Color"));

    // ---Coordinates begin point
    QGroupBox* groupCoordinateBeginPnt = new QGroupBox(widget);
    QVBoxLayout* convertLayoutBeginPnt = new QVBoxLayout(groupCoordinateBeginPnt);
    convertLayoutBeginPnt->setContentsMargins(6, 6, 6, 6);
    convertLayoutBeginPnt->setSpacing(4);

    QLineEdit* beginPntAsixX = (QLineEdit*)labelEdit(convertLayoutBeginPnt, QString("X"), true);
    QObject::connect(pRectangle, SIGNAL(valueConvertBeginPointX(const QString&)), beginPntAsixX, SLOT(setText(const QString&)));
    QLineEdit* beginPntAsixY = (QLineEdit*)labelEdit(convertLayoutBeginPnt, QString("Y"), true);
    QObject::connect(pRectangle, SIGNAL(valueConvertBeginPointY(const QString&)), beginPntAsixY, SLOT(setText(const QString&)));
    groupCoordinateBeginPnt->setTitle(QStringLiteral("Begin point"));

    // ---Coordinates end point
    QGroupBox* groupCoordinateEndPnt = new QGroupBox(widget);
    QVBoxLayout* convertLayoutEndPnt = new QVBoxLayout(groupCoordinateEndPnt);
    convertLayoutEndPnt->setContentsMargins(6, 6, 6, 6);
    convertLayoutEndPnt->setSpacing(4);

    QLineEdit* endPointConvertEditX = (QLineEdit*)labelEdit(convertLayoutEndPnt, QString("X"), true);
    QObject::connect(pRectangle, SIGNAL(valueConvertEndPointX(const QString&)), endPointConvertEditX, SLOT(setText(const QString&)));
    QLineEdit* endPointConvertEditY = (QLineEdit*)labelEdit(convertLayoutEndPnt, QString("Y"), true);
    QObject::connect(pRectangle, SIGNAL(valueConvertEndPointY(const QString&)), endPointConvertEditY, SLOT(setText(const QString&)));
    groupCoordinateEndPnt->setTitle(QStringLiteral("End point"));

    // ---Coordinates center point
    QGroupBox* groupCoordinateCenterPnt = new QGroupBox(widget);
    QVBoxLayout* convertLayoutCenterPnt = new QVBoxLayout(groupCoordinateCenterPnt);
    convertLayoutCenterPnt->setContentsMargins(6, 6, 6, 6);
    convertLayoutCenterPnt->setSpacing(4);
    QLineEdit* centerPointConvertEditX = (QLineEdit*)labelEdit(convertLayoutCenterPnt, QString("X"), true);
    QObject::connect(pRectangle, SIGNAL(valueConvertCenterPointX(const QString&)), centerPointConvertEditX, SLOT(setText(const QString&)));
    QLineEdit* centerPointConvertEditY = (QLineEdit*)labelEdit(convertLayoutCenterPnt, QString("Y"), true);
    QObject::connect(pRectangle, SIGNAL(valueConvertCenterPointY(const QString&)), centerPointConvertEditY, SLOT(setText(const QString&)));
    groupCoordinateCenterPnt->setTitle(QStringLiteral("Center point"));

    // add
    vLayout->addWidget(groupBtnColor);
    vLayout->addWidget(groupCoordinateBeginPnt);
    vLayout->addWidget(groupCoordinateEndPnt);
    vLayout->addWidget(groupCoordinateCenterPnt);
    tabWidget.addTab(widget, "Rectangle Widget");
}

// ---
static void InitGravityPoint(QWidget* widget, QVBoxLayout* vLayout, SpecialGravityPointWidget* pGravityPoint, QTabWidget& tabWidget)
{
    // ---Type
    QComboBox* combo = (QComboBox*)CreateTool(nullptr, ToolType::ToolComboBox, "Type", vLayout, { "Torus", "Torus and sphere" });
    QObject::connect(combo, SIGNAL(activated(int)), pGravityPoint, SLOT(UpdateType(int)));

    // ---Color
    QGroupBox* groupBtnColor = new QGroupBox(widget);
    QVBoxLayout* vGroupDefault = new QVBoxLayout(groupBtnColor);
    QtVision::ColorButton* button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Primary", vGroupDefault);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pGravityPoint, &SpecialGravityPointWidget::ChangePrimaryColor);
    button->SetColor(QColor(10, 141, 211));
    button = (QtVision::ColorButton*)CreateTool(groupBtnColor, ToolType::ToolColorButton, "Sphere", vGroupDefault);
    button->setDisabled(true);
    QObject::connect(button, &QtVision::ColorButton::chooseColor, pGravityPoint, &SpecialGravityPointWidget::ChangeColorSphere);
    button->SetColor(QColor(255, 255, 0));
    groupBtnColor->setTitle(QStringLiteral("Color"));
    pBtnClrSphereGravityPoint = button;

    // ---Size
    QSpinBox* spinBox = (QSpinBox*)CreateTool(nullptr, ToolType::ToolSpinBox, "Size", vLayout);
    spinBox->setRange(1, 100);
    spinBox->setValue(15);
    QObject::connect(spinBox, SIGNAL(valueChanged(int)), pGravityPoint, SLOT(ChangedSize(int)));

    // ---Width
    QSpinBox* widthBox = (QSpinBox*)CreateTool(nullptr, ToolType::ToolSpinBox, "Width", vLayout);
    widthBox->setRange(1, 100);
    widthBox->setValue(2);
    QObject::connect(widthBox, SIGNAL(valueChanged(int)), pGravityPoint, SLOT(ChangedWidth(int)));

    QObject::connect(combo, (void (QComboBox::*)(int)) & QComboBox::activated, [&](int index)
        {
            switch (index)
            {
            case 0:
                pBtnClrSphereGravityPoint->setDisabled(true);
                break;
            case 1:
                pBtnClrSphereGravityPoint->setDisabled(false);
                break;
            default:
                break;
            }
        });

    // add
    vLayout->addWidget(groupBtnColor);
    tabWidget.addTab(widget, "GravityPoint Widget");
}

// ---
static void InitWidgets(QtVision::QtOpenGLSceneWidget* pSpecialWidgets, QTabWidget& tabWidget)
{
    pSpecialWidgets->setMinimumSize(QSize(200, 100));

    QWidget* widget = new QWidget();
    QHBoxLayout* hLayout = new QHBoxLayout(widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pSpecialWidgets, 1);
    hLayout->addLayout(vLayout);

    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision special widgets"));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pSpecialWidgets, &QtVision::QtOpenGLWidget::showCompanyWebSite);
    vLayout->addWidget(info);
    if (SpecialHotPointWidget* pHotPoint = dynamic_cast<SpecialHotPointWidget*>(pSpecialWidgets))
    {
        QtVision::QtAutoHideWindow* pAutoHideWindow = pSpecialWidgets->headToolbar();
        pAutoHideWindow->toolBar()->setAllowedAreas(Qt::TopToolBarArea);
        InitHotPoint(widget, vLayout, pHotPoint, tabWidget);
    }
    else if (SpecialPlacementWidget* pPlacment = dynamic_cast<SpecialPlacementWidget*>(pSpecialWidgets))
    {
        QtVision::QtAutoHideWindow* pAutoHideWindow = pSpecialWidgets->headToolbar();
        pAutoHideWindow->toolBar()->setAllowedAreas(Qt::TopToolBarArea);
        InitPlacment(widget, vLayout, pPlacment, tabWidget);
    }
    else if (SpecialRectangleWidget* pRectangle = dynamic_cast<SpecialRectangleWidget*>(pSpecialWidgets))
    {
        InitRectangle(widget, vLayout, pRectangle, tabWidget);
    }
    else if (SpecialGravityPointWidget* pGravityPoint = dynamic_cast<SpecialGravityPointWidget*>(pSpecialWidgets))
    {
        QtVision::QtAutoHideWindow* pAutoHideWindow = pSpecialWidgets->headToolbar();
        pAutoHideWindow->toolBar()->setAllowedAreas(Qt::TopToolBarArea);
        InitGravityPoint(widget, vLayout, pGravityPoint, tabWidget);
    }
}

// ---
int main(int argc, char** argv)
{
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Special Widgets");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QMainWindow mainWindow;

    QWidget* centralwidget = new QWidget(&mainWindow);
    QGridLayout* gridLayout = new QGridLayout(centralwidget);
    gridLayout->setSpacing(0);
    gridLayout->setContentsMargins(0, 0, 0, 0);
    QTabWidget* tabWidget = new QTabWidget(centralwidget);
    tabWidget->setTabPosition(QTabWidget::North);

    SpecialHotPointWidget* pHotPointWidget = new SpecialHotPointWidget();
    InitWidgets(pHotPointWidget, *tabWidget);

    SpecialPlacementWidget* pPlacmentWidget = new SpecialPlacementWidget();
    InitWidgets(pPlacmentWidget, *tabWidget);

    SpecialRectangleWidget* pRectangleWidget = new SpecialRectangleWidget();
    InitWidgets(pRectangleWidget, *tabWidget);

    SpecialGravityPointWidget* pGravityPointWidget = new SpecialGravityPointWidget();
    InitWidgets(pGravityPointWidget, *tabWidget);

    // Show window
    gridLayout->addWidget(tabWidget, 0, 0, 1, 1);
    mainWindow.setCentralWidget(centralwidget);
    QtVision::setWindowPosition(mainWindow);

   // QtVision::setWindowPosition(widget);
    mainWindow.show();
    return app.exec();
}
