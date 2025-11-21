#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QProgressBar>
#include <QGroupBox>
#include <QToolButton>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QCheckBox>
#include <QLineEdit>

#include <QScreen>

#include <vsn_application.h>
#include "openscene.h"

#include <last.h>

static QSize sizeIcons = QSize(28, 28);

// ---
static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, 
    bool doubleEdit, bool readOnly, int strMaxWidth)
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

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Open Scene");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    OpenScene* pOpenScene = new OpenScene();

    pOpenScene->setMinimumSize(QSize(200, 100));
    pOpenScene->headToolbar(true);

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pOpenScene, 1);
    hLayout->addLayout(vLayout);
    widget.setWindowTitle(QObject::tr("Open Scene"));
    QObject::connect(pOpenScene, SIGNAL(windowTitleChanged(const QString&)), 
        &widget, SLOT(setWindowTitle(const QString)));

    // Create control widgets
    QCommandLinkButton* openFullScene = new QCommandLinkButton();
    openFullScene->setText(QObject::tr("Open Scene"));
    openFullScene->setIcon(QIcon(":/res/add_fromfile_32.png"));
    openFullScene->setIconSize(QSize(32, 32));
    QObject::connect(openFullScene, SIGNAL(released()), pOpenScene, SLOT(slotOpenModel()));

    QCommandLinkButton* saveFullScene = new QCommandLinkButton();
    saveFullScene->setText(QObject::tr("Save Scene"));
    saveFullScene->setIcon(QIcon(":/res/save_file32.png"));
    saveFullScene->setIconSize(QSize(32, 32));
    QObject::connect(saveFullScene, SIGNAL(released()), pOpenScene, SLOT(slotSaveModel()));

    // Navigation
    QGroupBox* groupNavigation = new QGroupBox(&widget);
    groupNavigation->setTitle(QObject::tr("Navigation"));
    QFormLayout* navigationLayout = new QFormLayout(groupNavigation);
    navigationLayout->setContentsMargins(6, 6, 6, 6);
    navigationLayout->setSpacing(2);
    QHBoxLayout* rowLayoutNavigation = new QHBoxLayout();
    QToolButton* button = createToolButton(QIcon(":/res/zoombox.png"), rowLayoutNavigation, true, "Navigation", OpenScene::ZoomBox);
    QObject::connect(button, &QToolButton::released, pOpenScene, &OpenScene::runProcessNavigation);
    QObject::connect(pOpenScene, &OpenScene::setZoomBoxChecked, button, &QToolButton::setChecked);

    button = createToolButton(QIcon(":/res/rotate.png"), rowLayoutNavigation, true, "Navigation", OpenScene::Rotate);
    QObject::connect(button, &QToolButton::released, pOpenScene, &OpenScene::runProcessNavigation);
    QObject::connect(pOpenScene, &OpenScene::setRotateChecked, button, &QToolButton::setChecked);

    navigationLayout->addRow(rowLayoutNavigation);

    // Smooth Option
    QGroupBox* groupSmooth = new QGroupBox(&widget);
    groupSmooth->setCheckable(true);
    groupSmooth->setChecked(false);
    groupSmooth->setTitle(QObject::tr("Smooth transition"));
    QVBoxLayout* vGroupDuration = new QVBoxLayout(groupSmooth);
    vGroupDuration->setContentsMargins(6, 6, 6, 6);
    QDoubleSpinBox* editDuration = (QDoubleSpinBox*)labelEdit(vGroupDuration, QObject::tr("Duration:"), true, false, -1);
    editDuration->setValue(pOpenScene->smoothTransitionDuration());
    editDuration->setSuffix(QString("sec"));
    editDuration->setRange(0.1, 2.0);
    editDuration->setSingleStep(0.2);
    QObject::connect(editDuration, SIGNAL(valueChanged(double)), pOpenScene, SLOT(slotSmoothTransitionDurationChanged(double)));
    QObject::connect(groupSmooth, SIGNAL(toggled(bool)), pOpenScene, SLOT(slotSmoothTransitionChanged(bool)));
    groupSmooth->setChecked(true);

    QGroupBox* groupGenerator = new QGroupBox(&widget);
    groupGenerator->setTitle(QObject::tr("Scene generator"));
    QVBoxLayout* vGroupGenerator = new QVBoxLayout(groupGenerator);
    vGroupGenerator->setContentsMargins(6, 6, 6, 6);
    QCheckBox* pCheckingBodies = new QCheckBox(QObject::tr("checking the equality of bodies"), nullptr);
    QObject::connect(pCheckingBodies, &QCheckBox::stateChanged, pOpenScene, &OpenScene::slotCheckingBodies);
    vGroupGenerator->addWidget(pCheckingBodies);

    // ProgressBar
    QFormLayout* progressLayout = new QFormLayout(&widget);
    QProgressBar* progressBar = new QProgressBar();
    progressBar->setAlignment(Qt::AlignHCenter);
    progressBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    progressBar->hide();
    QObject::connect(pOpenScene, &OpenScene::buildProgress, progressBar, &QProgressBar::setValue);
    QObject::connect(pOpenScene, &OpenScene::setProgressRange, progressBar, &QProgressBar::setRange);
    QObject::connect(pOpenScene, &OpenScene::resetProgress, progressBar, &QProgressBar::reset);
    QObject::connect(pOpenScene, &OpenScene::setVisibleProgress, progressBar, &QGroupBox::setVisible);
    progressLayout->addRow(progressBar);

    // add
    vLayout->addWidget(openFullScene, 0, Qt::AlignTop);
    vLayout->addWidget(saveFullScene, 0, Qt::AlignTop);
    vLayout->addWidget(groupNavigation, 0, Qt::AlignTop);
    vLayout->addWidget(groupSmooth, 0, Qt::AlignTop);
    vLayout->addWidget(groupGenerator, 0, Qt::AlignTop);
    vLayout->addLayout(progressLayout);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
