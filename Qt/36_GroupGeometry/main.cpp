#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QComboBox>
#include <QProgressBar>
#include <QGroupBox>
#include <QToolButton>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QDockWidget>

#include <vsn_application.h>
#include "groupgeometry.h"

#include <last.h>

static QSize sizeIcons = QSize(28, 28);

static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, bool doubleEdit, bool readOnly, int strMaxWidth)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
    QWidget* lineEdit = nullptr;
    if (doubleEdit)
        lineEdit = new QDoubleSpinBox();
    else
    {
        lineEdit = new QLineEdit();
        ((QLineEdit*)lineEdit)->setReadOnly(readOnly);
    }
    labelKey->setBuddy(lineEdit);
    if (strMaxWidth != -1)
        labelKey->setMinimumWidth(strMaxWidth);
    hGroupLayout->addWidget(labelKey);
    hGroupLayout->addWidget(lineEdit);
    if (vGroupLayout)
        vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
}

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

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Group Geometry");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QObject::tr("Group Geometry"));

    GroupGeometry* pOpenScene = new GroupGeometry();
    pOpenScene->headToolbar();

    QObject::connect(pOpenScene, SIGNAL(windowTitleChanged(const QString&)), 
        &mainWindow, SLOT(setWindowTitle(const QString)));

    QDockWidget* pDockGeometryList = new QDockWidget(QObject::tr("Scene objects"));
    pDockGeometryList->setFeatures(QDockWidget::NoDockWidgetFeatures);
    QWidget* pGeometryList = pOpenScene->createGeometryList(pDockGeometryList);
    pDockGeometryList->setWidget(pGeometryList);
    mainWindow.addDockWidget(Qt::LeftDockWidgetArea, pDockGeometryList);

    QWidget& widget = *new QWidget();
    mainWindow.setCentralWidget(&widget);

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->setContentsMargins(0, 0, 0, 0);
    hLayout->addWidget(pOpenScene, 1);
    hLayout->addLayout(vLayout);

    // Create control widgets
    QCommandLinkButton* openFullScene = new QCommandLinkButton();
    openFullScene->setText(QObject::tr("Open Scene"));
    openFullScene->setIcon(QIcon(":/res/add_fromfile_32.png"));
    openFullScene->setIconSize(QSize(32, 32));
    QObject::connect(openFullScene, SIGNAL(released()), pOpenScene, SLOT(openModel()));

    QCommandLinkButton* saveFullScene = new QCommandLinkButton();
    saveFullScene->setText(QObject::tr("Save Scene"));
    saveFullScene->setIcon(QIcon(":/res/save_file32.png"));
    saveFullScene->setIconSize(QSize(32, 32));
    QObject::connect(saveFullScene, SIGNAL(released()), pOpenScene, SLOT(saveModel()));

    // Navigation
    QGroupBox* groupNavigation = new QGroupBox(&widget);
    groupNavigation->setTitle(QObject::tr("Navigation"));
    QFormLayout* navigationLayout = new QFormLayout(groupNavigation);
    navigationLayout->setContentsMargins(6, 6, 6, 6);
    navigationLayout->setSpacing(2);
    QHBoxLayout* rowLayoutNavigation = new QHBoxLayout();
    QToolButton* button = createToolButton(QIcon(":/res/zoombox.png"), rowLayoutNavigation, true, "Navigation", GroupGeometry::ZoomBox);
    QObject::connect(button, &QToolButton::released, pOpenScene, &GroupGeometry::runProcessZoomBox);
    QObject::connect(pOpenScene, &GroupGeometry::setZoomBoxChecked, button, &QToolButton::setChecked);
    
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    hGroupLayout->setContentsMargins(0, 0, 0, 0);
    hGroupLayout->setSpacing(0);
    QComboBox* rotationComboBox = new QComboBox();
    rotationComboBox->addItem("Rotation", QVariant(PrCameraComplexRotation::Rotation));
    rotationComboBox->addItem("Free Rotation", QVariant(PrCameraComplexRotation::FreeRotation));
    rotationComboBox->addItem("Constrained Rotation", QVariant(PrCameraComplexRotation::ConstrainedRotation));
    QObject::connect(rotationComboBox, SIGNAL(currentIndexChanged(int)), pOpenScene, SLOT(rotationTypeChanged(int)));
    hGroupLayout->addWidget(rotationComboBox);
    rowLayoutNavigation->addLayout(hGroupLayout);
    navigationLayout->addRow(rowLayoutNavigation);

    // Smooth Option
    QGroupBox* groupSmooth = new QGroupBox(&widget);
    groupSmooth->setCheckable(true);
    groupSmooth->setChecked(false);
    groupSmooth->setTitle(QObject::tr("smooth transition"));
    QVBoxLayout* vGroupDuration = new QVBoxLayout(groupSmooth);
    QDoubleSpinBox* editDuration = (QDoubleSpinBox*)labelEdit(vGroupDuration, QObject::tr("Duration:"), true, false, -1);
    editDuration->setValue(pOpenScene->GetSmoothTransitionDuration());
    editDuration->setSuffix(QString("sec"));
    editDuration->setRange(0.1, 2.0);
    editDuration->setSingleStep(0.2);
    QObject::connect(editDuration, SIGNAL(valueChanged(double)), pOpenScene, SLOT(slotSmoothTransitionDurationChanged(double)));
    QObject::connect(groupSmooth, SIGNAL(toggled(bool)), pOpenScene, SLOT(slotSmoothTransitionChanged(bool)));
    groupSmooth->setChecked(true);

    // ProgressBar
    QFormLayout* progressLayout = new QFormLayout(&widget);
    QProgressBar* progressBar = new QProgressBar();
    progressBar->setAlignment(Qt::AlignHCenter);
    progressBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    progressBar->hide();
    QObject::connect(pOpenScene, &GroupGeometry::buildProgress, progressBar, &QProgressBar::setValue);
    QObject::connect(pOpenScene, &GroupGeometry::setProgressRange, progressBar, &QProgressBar::setRange);
    QObject::connect(pOpenScene, &GroupGeometry::resetProgress, progressBar, &QProgressBar::reset);
    QObject::connect(pOpenScene, &GroupGeometry::setVisibleProgress, progressBar, &QGroupBox::setVisible);
    progressLayout->addRow(progressBar);

    QFormLayout* addDeleteLayout = new QFormLayout(&widget);
    QGroupBox* groupAddDelete = new QGroupBox(&widget);
    groupAddDelete->setTitle(QObject::tr("Add/Delete body"));
    QVBoxLayout* vAddDeleteLayout = new QVBoxLayout(groupAddDelete);
    vAddDeleteLayout->setSpacing(2);
    QPushButton* pushButton = new QPushButton("Add");
    pushButton->setEnabled(false);
    QObject::connect(pushButton, &QPushButton::released, pOpenScene, &GroupGeometry::addBody);
    QObject::connect(pOpenScene, &GroupGeometry::setAddBodyEnabled, pushButton, &QPushButton::setEnabled);
    vAddDeleteLayout->addWidget(pushButton);

    pushButton = new QPushButton("Delete");
    pushButton->setEnabled(false);
    QObject::connect(pushButton, &QPushButton::released, pOpenScene, &GroupGeometry::deleteBody);
    QObject::connect(pOpenScene, &GroupGeometry::setDeleteBodyEnabled, pushButton, &QPushButton::setEnabled);
    vAddDeleteLayout->addWidget(pushButton);

    addDeleteLayout->addRow(groupAddDelete);

    QPushButton* pushButtonColor = new QPushButton("Color");
    pushButtonColor->setEnabled(false);
    QObject::connect(pushButtonColor, &QPushButton::released, pOpenScene, &GroupGeometry::changeColor);
    QObject::connect(pOpenScene, &GroupGeometry::setDeleteBodyEnabled, pushButtonColor, &QPushButton::setEnabled);

    // add
    vLayout->addWidget(openFullScene, 0, Qt::AlignTop);
    vLayout->addWidget(saveFullScene, 0, Qt::AlignTop);
    vLayout->addWidget(groupNavigation, 0, Qt::AlignTop);
    vLayout->addWidget(groupSmooth, 0, Qt::AlignTop);
    vLayout->addWidget(pushButtonColor, 0, Qt::AlignTop);
    vLayout->addLayout(addDeleteLayout, 1);
    vLayout->addLayout(progressLayout);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
