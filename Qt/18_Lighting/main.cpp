#include <QApplication>
#include <qdesktopwidget.h>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QComboBox>
#include <QGroupBox>
#include <QLabel>
#include <QMainWindow>
#include <QDockWidget>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QScreen>

#include <vsn_application.h>
#include "lighting.h"

#include <last.h>

enum class ToolType
{
   ToolLineEdit = 0,
   ToolDoubleSpinBox = 1,
   ToolCheck = 2,
};

static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, ToolType eTool, bool readOnly, int strMaxWidth)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = nullptr;
    if(!str.isEmpty())
        labelKey = new QLabel(str);
    QWidget* lineEdit = nullptr;
    if (eTool == ToolType::ToolDoubleSpinBox)
        lineEdit = new QDoubleSpinBox();
    else  if (eTool == ToolType::ToolCheck)
        lineEdit = new QCheckBox();
    else
    {
        lineEdit = new QLineEdit();
        ((QLineEdit*)lineEdit)->setReadOnly(readOnly);
    }
    if (!str.isEmpty())
    {
        labelKey->setBuddy(lineEdit);
        if (strMaxWidth != -1)
            labelKey->setMinimumWidth(strMaxWidth);
        hGroupLayout->addWidget(labelKey);
    }
    hGroupLayout->addWidget(lineEdit);
    if (vGroupLayout)
        vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
}

static QTableWidget* CreateLuminariesTable(QWidget* parent, Lighting* pLighting)
{
    QTableWidget* luminariesTable = new QTableWidget(parent);
    luminariesTable->setColumnCount(3);
    luminariesTable->setShowGrid(false);
    luminariesTable->setSelectionMode(QAbstractItemView::SingleSelection);
    luminariesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    luminariesTable->setHorizontalHeaderItem(0, new QTableWidgetItem(QString("Enabled")));
    luminariesTable->setHorizontalHeaderItem(1, new QTableWidgetItem(QString("Name")));
    luminariesTable->setHorizontalHeaderItem(2, new QTableWidgetItem(QString("Id")));
    luminariesTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeMode::ResizeToContents);
    luminariesTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeMode::Stretch);
    luminariesTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeMode::Stretch);
    QObject::connect(luminariesTable, SIGNAL(itemSelectionChanged()), pLighting, SLOT(lightSelectionChanged()));
    QObject::connect(luminariesTable, SIGNAL(cellChanged(int, int)), pLighting, SLOT(renameTable(int, int)));
    return luminariesTable;
}


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Lighting");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QObject::tr("Lighting"));

    Lighting* pLighting = new Lighting();
    pLighting->setMinimumSize(QSize(200, 100));

    QWidget& panelWidget = *new QWidget();
    QHBoxLayout* hPanelWidgetLayout = new QHBoxLayout(&panelWidget);
    QVBoxLayout* vPanelWidgetLayout = new QVBoxLayout();
    vPanelWidgetLayout->setAlignment(Qt::AlignTop);
    hPanelWidgetLayout->addWidget(pLighting, 1);
    hPanelWidgetLayout->addLayout(vPanelWidgetLayout);

    QDockWidget* pDockGeometryList = new QDockWidget();
    pDockGeometryList->setFeatures(QDockWidget::NoDockWidgetFeatures);
    pDockGeometryList->setWidget(&panelWidget);

    QWidget* pGeometryList = CreateLuminariesTable(pDockGeometryList, pLighting);
    pLighting->setLuminariesTable(dynamic_cast<QTableWidget*>(pGeometryList));
    mainWindow.addDockWidget(Qt::LeftDockWidgetArea, pDockGeometryList);

    QWidget& widget = *new QWidget();
    mainWindow.setCentralWidget(&widget);

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pLighting, 1);
    hLayout->addLayout(vLayout);

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision Lighting"));
    info->setDescription(QString::fromLatin1("This example shows that you can add or remove lighting and change lighting position."));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pLighting, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* pGroupFilter = new QGroupBox(&widget);
    pGroupFilter->setTitle(QStringLiteral("Light control"));
    //  ----------------------------------------------------------------------
    QHBoxLayout* hGroupButtonsLayout = new QHBoxLayout(pGroupFilter);
    QPushButton* createLight = new QPushButton("Create");
    QObject::connect(createLight, SIGNAL(released()), pLighting, SLOT(createNewLight()));
    QPushButton* destroyLight = new QPushButton("Destroy");
    QObject::connect(destroyLight, SIGNAL(released()), pLighting, SLOT(destroyLight()));
    QObject::connect(pLighting, SIGNAL(setEnabledCreate(bool)), createLight, SLOT(setEnabled(bool)));
    QObject::connect(pLighting, SIGNAL(setEnabledDestroy(bool)), destroyLight, SLOT(setEnabled(bool)));
    hGroupButtonsLayout->addWidget(createLight);
    hGroupButtonsLayout->addWidget(destroyLight);

    QGroupBox* groupType = new QGroupBox();
    groupType->setTitle(QStringLiteral("Type"));

    QVBoxLayout* vLayoutType = new QVBoxLayout(groupType);
    QComboBox* typeLight = new QComboBox();
    typeLight->addItem("Point", QVariant(Light::PointLight));
    typeLight->addItem("Direction", QVariant(Light::DirectionLight));
    typeLight->addItem("Spot", QVariant(Light::SpotLight));

    //QObject::connect(typeLight, SIGNAL(currentIndexChanged(int)), pLighting, SLOT(typeLightChanged(int)));
    QObject::connect(pLighting, SIGNAL(setTypeLight(int)), typeLight, SLOT(setCurrentIndex(int)));
    vLayoutType->addWidget(typeLight);
    pLighting->setComboBox(typeLight);

    //  ------------------------------------------------------------------------
    QGroupBox* groupColor = new QGroupBox();
    groupColor->setTitle(QStringLiteral("Parameter"));
    QVBoxLayout* vLayoutParam = new QVBoxLayout(groupColor);
    QHBoxLayout* hGroupButtonsAmbient = new QHBoxLayout();
    QPushButton* ambientButton = new QPushButton("Ambient");
    hGroupButtonsAmbient->addWidget(ambientButton);
    QObject::connect(ambientButton, SIGNAL(released()), pLighting, SLOT(ambientChanged()));
    QLabel* ambientLabel = new QLabel();
    ambientLabel->setFixedWidth(24);
    ambientLabel->setFixedHeight(24);
    pLighting->setAmbientLabel(ambientLabel);
    hGroupButtonsAmbient->addWidget(ambientLabel);
    vLayoutParam->addLayout(hGroupButtonsAmbient);

    QHBoxLayout* hGroupButtonsDiffuse = new QHBoxLayout();
    QPushButton* diffuseButton = new QPushButton("Diffuse");
    hGroupButtonsDiffuse->addWidget(diffuseButton);
    QObject::connect(diffuseButton, SIGNAL(released()), pLighting, SLOT(diffuseChanged()));
    QLabel* diffuseLabel = new QLabel();
    diffuseLabel->setFixedWidth(24);
    diffuseLabel->setFixedHeight(24);
    pLighting->setDiffuseLabel(diffuseLabel);
    hGroupButtonsDiffuse->addWidget(diffuseLabel);
    vLayoutParam->addLayout(hGroupButtonsDiffuse);

    QHBoxLayout* hGroupButtonsSpecular = new QHBoxLayout();
    QPushButton* specularButton = new QPushButton("Specular");
    hGroupButtonsSpecular->addWidget(specularButton);
    QObject::connect(specularButton, SIGNAL(released()), pLighting, SLOT(specularChanged()));
    QLabel* specularLabel = new QLabel();
    specularLabel->setFixedWidth(24);
    specularLabel->setFixedHeight(24);
    pLighting->setSpecularLabel(specularLabel);
    hGroupButtonsSpecular->addWidget(specularLabel);
    vLayoutParam->addLayout(hGroupButtonsSpecular);

    //  ----------------------------------------------------------------------
    QGroupBox* groupPosition = new QGroupBox();
    groupPosition->setTitle(QStringLiteral("Position"));
    QVBoxLayout* vLayoutPos = new QVBoxLayout(groupPosition);
    QLineEdit* editX = (QLineEdit*)labelEdit(vLayoutPos, "X", ToolType::ToolLineEdit/*tool*/, true/*readOnly*/, -1/*strMaxWidth*/);
    QObject::connect(pLighting, SIGNAL(valueXMainLightChanged(const QString&)), editX, SLOT(setText(const QString&)));
    QLineEdit* editY = (QLineEdit*)labelEdit(vLayoutPos, "Y", ToolType::ToolLineEdit/*tool*/, true/*readOnly*/, -1/*strMaxWidth*/);
    QObject::connect(pLighting, SIGNAL(valueYMainLightChanged(const QString&)), editY, SLOT(setText(const QString&)));
    QLineEdit* editZ = (QLineEdit*)labelEdit(vLayoutPos, "Z", ToolType::ToolLineEdit/*tool*/, true/*readOnly*/, -1/*strMaxWidth*/);
    QObject::connect(pLighting, SIGNAL(valueZMainLightChanged(const QString&)), editZ, SLOT(setText(const QString&)));
    QLineEdit* editAlpha = (QLineEdit*)labelEdit(vLayoutPos, "Alpha", ToolType::ToolLineEdit/*tool*/, true/*readOnly*/, -1/*strMaxWidth*/);
    QObject::connect(pLighting, SIGNAL(valueAMainLightChanged(const QString&)), editAlpha, SLOT(setText(const QString&)));
    QObject::connect(pLighting, SIGNAL(setCheckStatic(bool)), editAlpha, SLOT(setEnabled(bool)));
    QLineEdit* editBeta = (QLineEdit*)labelEdit(vLayoutPos, "Beta  ", ToolType::ToolLineEdit/*tool*/, true/*readOnly*/, -1/*strMaxWidth*/);
    QObject::connect(pLighting, SIGNAL(valueBMainLightChanged(const QString&)), editBeta, SLOT(setText(const QString&)));
    QObject::connect(pLighting, SIGNAL(setCheckStatic(bool)), editBeta, SLOT(setEnabled(bool)));
    QCheckBox* checkBox = (QCheckBox*)labelEdit(vLayoutPos, "", ToolType::ToolCheck/*tool*/, true/*readOnly*/, -1/*strMaxWidth*/);
    checkBox->setChecked(true);
    QObject::connect(checkBox, SIGNAL(clicked(bool)), pLighting, SLOT(staticposition(bool)));
    QObject::connect(pLighting, SIGNAL(setCheckStatic(bool)), checkBox, SLOT(setChecked(bool)));
    checkBox->setText("Staatic");
    //------------------------------------------------------------------------
    QGroupBox* groupSlider = new QGroupBox();
    groupSlider->setTitle(QStringLiteral("Intensity"));
    pLighting->setGroupIntensityWidget(groupSlider);
    QVBoxLayout* vLayoutSlider = new QVBoxLayout(groupSlider);

    QSlider* constantSlider = new QSlider();
    constantSlider->setObjectName(QString::fromUtf8("constantSlider"));
    constantSlider->setMaximum(100);
    constantSlider->setValue(100);
    constantSlider->setOrientation(Qt::Horizontal);
    QObject::connect(constantSlider, SIGNAL(valueChanged(int)), pLighting, SLOT(constantChanged(int)));
    vLayoutSlider->addWidget(constantSlider);

    QSlider* linearSlider = new QSlider();
    linearSlider->setObjectName(QString::fromUtf8("linearSlider"));
    linearSlider->setMaximum(100);
    linearSlider->setOrientation(Qt::Horizontal);
    QObject::connect(linearSlider, SIGNAL(valueChanged(int)), pLighting, SLOT(linearChanged(int)));
    vLayoutSlider->addWidget(linearSlider);

    QSlider* quadraticSlider = new QSlider();
    quadraticSlider->setObjectName(QString::fromUtf8("quadraticSlider"));
    quadraticSlider->setMaximum(100);
    quadraticSlider->setOrientation(Qt::Horizontal);
    QObject::connect(quadraticSlider, SIGNAL(valueChanged(int)), pLighting, SLOT(quadraticChanged(int)));
    vLayoutSlider->addWidget(quadraticSlider);
    //------------------------------------------------------------------------
    QGroupBox* groupSpot = new QGroupBox();
    groupSpot->setTitle(QStringLiteral("Spot"));
    pLighting->setGroupSpotWidget(groupSpot);
    QVBoxLayout* vLayoutSpot = new QVBoxLayout(groupSpot);
    QDoubleSpinBox* spinBoxAngle = (QDoubleSpinBox*)labelEdit(vLayoutSpot, "Angle", ToolType::ToolDoubleSpinBox/*doubleEdit*/, false/*readOnly*/, -1/*strMaxWidth*/);
    spinBoxAngle->setDecimals(0);
    spinBoxAngle->setRange(0, 180);
    spinBoxAngle->setValue(180);
    QObject::connect(spinBoxAngle, SIGNAL(valueChanged(double)), pLighting, SLOT(angleValueChanged(double)));

    QDoubleSpinBox* editSpotX = (QDoubleSpinBox*)labelEdit(vLayoutSpot, "DirX", ToolType::ToolDoubleSpinBox/*doubleEdit*/, false/*readOnly*/, -1/*strMaxWidth*/);
    editSpotX->setRange(-2, 2);
    editSpotX->setValue(0);
    QObject::connect(editSpotX, SIGNAL(valueChanged(double)), pLighting, SLOT(dirXValueChanged(double)));
    QDoubleSpinBox* editSpotY = (QDoubleSpinBox*)labelEdit(vLayoutSpot, "DirY", ToolType::ToolDoubleSpinBox/*doubleEdit*/, false/*readOnly*/, -1/*strMaxWidth*/);
    editSpotY->setRange(-2, 2);
    editSpotY->setValue(0);
    QObject::connect(editSpotY, SIGNAL(valueChanged(double)), pLighting, SLOT(dirYValueChanged(double)));
    QDoubleSpinBox* editSpotZ = (QDoubleSpinBox*)labelEdit(vLayoutSpot, "DirZ", ToolType::ToolDoubleSpinBox/*doubleEdit*/, false/*readOnly*/, -1/*strMaxWidth*/);
    editSpotZ->setRange(-2, 2);
    editSpotZ->setValue(-1);
    QObject::connect(editSpotZ, SIGNAL(valueChanged(double)), pLighting, SLOT(dirZValueChanged(double)));

    QSlider* exponentSlider = new QSlider();
    exponentSlider->setObjectName(QString::fromUtf8("exponentSlider"));
    exponentSlider->setMaximum(100);
    exponentSlider->setOrientation(Qt::Horizontal);
    QObject::connect(exponentSlider, SIGNAL(valueChanged(int)), pLighting, SLOT(exponentChanged(int)));
    vLayoutSpot->addWidget(exponentSlider);
    //------------------------------------------------------------------------
    groupSlider->setEnabled(false);
    groupSpot->setEnabled(false);
    QObject::connect(typeLight, (void (QComboBox::*)(int))& QComboBox::activated, [&](int index)
        {
            pLighting->typeLightChanged(index);
            groupSlider->setEnabled(false);
            groupSpot->setEnabled(false);
            switch (index)
            {
            case 0:
                groupSlider->setEnabled(true);
                break;
            case 2:
                groupSlider->setEnabled(true);
                groupSpot->setEnabled(true);
                break;
            default:
                break;
            }
        });
    //------------------------------------------------------------------------
    vPanelWidgetLayout->addWidget(pGroupFilter);
    vPanelWidgetLayout->addWidget(pGeometryList);
    vLayout->addWidget(info);
    vLayout->addWidget(groupType);
    vLayout->addWidget(groupColor);
    vLayout->addWidget(groupPosition);
    vLayout->addWidget(groupSlider);
    vLayout->addWidget(groupSpot);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
