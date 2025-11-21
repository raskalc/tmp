#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QProgressBar>
#include <QGroupBox>
#include <QCheckBox>
#include <QToolButton>
#include <QDoubleSpinBox>
#include <QLabel>
//#include <QLineEdit>
#include <QMainWindow>
#include <QDockWidget>

#include <vsn_application.h>
#include "postprocess.h"

#include <last.h>

static QSize sizeIcons = QSize(28, 28);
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
    mainWindow.setWindowTitle(QObject::tr("Post Process"));

    PostProcess* postProcessView = new PostProcess();
    postProcessView->headToolbar();

    QDockWidget* pDockGeometryList = new QDockWidget(QObject::tr("Process Info"));
    pDockGeometryList->setFeatures(QDockWidget::NoDockWidgetFeatures);
    QWidget* pGeometryList = postProcessView->createGeometryList(pDockGeometryList);
    pDockGeometryList->setWidget(pGeometryList);
    mainWindow.addDockWidget(Qt::LeftDockWidgetArea, pDockGeometryList);

    QWidget& widget = *new QWidget();
    mainWindow.setCentralWidget(&widget);

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->setContentsMargins(0, 0, 0, 0);

    hLayout->addWidget(postProcessView, 1);
    hLayout->addLayout(vLayout);

    // Create control widgets
    QCommandLinkButton* openFullScene = new QCommandLinkButton();
    openFullScene->setText(QObject::tr("Open Scene"));
    openFullScene->setIcon(QIcon(":/res/add_fromfile_32.png"));
    openFullScene->setIconSize(QSize(32, 32));
    QObject::connect(openFullScene, SIGNAL(released()), postProcessView, SLOT(openModel()));

    QCommandLinkButton* saveFullScene = new QCommandLinkButton();
    saveFullScene->setText(QObject::tr("Save Scene"));
    saveFullScene->setIcon(QIcon(":/res/save_file32.png"));
    saveFullScene->setIconSize(QSize(32, 32));
    QObject::connect(saveFullScene, SIGNAL(released()), postProcessView, SLOT(saveModel()));

    QGroupBox* groupPostProcess = new QGroupBox(&widget);
    groupPostProcess->setTitle(QObject::tr("Post process"));
    QVBoxLayout* vGroupPostProcess = new QVBoxLayout(groupPostProcess);
    vGroupPostProcess->setContentsMargins(6, 6, 6, 6);
    QCheckBox* uniteVertices = new QCheckBox();
    QObject::connect(uniteVertices, SIGNAL(stateChanged(int)), postProcessView, SLOT(stateUniteVerticesChanged(int)));
    uniteVertices->setText(QObject::tr("&Unite vertices process"));
    vGroupPostProcess->addWidget(uniteVertices);
    
    // ProgressBar
    QFormLayout* progressLayout = new QFormLayout(&widget);
    QProgressBar* progressBar = new QProgressBar();
    progressBar->setAlignment(Qt::AlignHCenter);
    progressBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    progressBar->hide();
    QObject::connect(postProcessView, &PostProcess::buildProgress, progressBar, &QProgressBar::setValue);
    QObject::connect(postProcessView, &PostProcess::setProgressRange, progressBar, &QProgressBar::setRange);
    QObject::connect(postProcessView, &PostProcess::resetProgress, progressBar, &QProgressBar::reset);
    QObject::connect(postProcessView, &PostProcess::setVisibleProgress, progressBar, &QGroupBox::setVisible);
    progressLayout->addRow(progressBar);
    // add
    vLayout->addWidget(openFullScene, 0, Qt::AlignTop);
    vLayout->addWidget(saveFullScene, 0, Qt::AlignTop);
    vLayout->addWidget(groupPostProcess, 0, Qt::AlignTop);
    vLayout->addLayout(progressLayout);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
