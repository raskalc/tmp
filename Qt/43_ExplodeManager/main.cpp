#include <vsn_application.h>
#include <QApplication>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QGroupBox>
#include <QMainWindow>
#include <QDockWidget>
#include "explodewidget.h"

#include <last.h>

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Explode Scene");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QObject::tr("Explode Scene"));

    ExplodeWidget* pOpenScene = new ExplodeWidget();
    pOpenScene->headToolbar(true);

    QObject::connect(pOpenScene, SIGNAL(windowTitleChanged(const QString&)), 
        &mainWindow, SLOT(setWindowTitle(const QString)));

    QDockWidget* pDockGeometryList = new QDockWidget(QObject::tr("Scene segments"));
    pDockGeometryList->setFeatures(QDockWidget::NoDockWidgetFeatures);
    QWidget* pGeometryList = pOpenScene->createGeometryList(pDockGeometryList);
    pDockGeometryList->setWidget(pGeometryList);
    mainWindow.addDockWidget(Qt::LeftDockWidgetArea, pDockGeometryList);

    QWidget& widget = *new QWidget();
    mainWindow.setCentralWidget(&widget);

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->setContentsMargins(2, 2, 2, 2); // setMargin(2);

    hLayout->addWidget(pOpenScene, 1);
    hLayout->addLayout(vLayout);
    // Create control widgets
    ///////////////////////////////////////////////////////////////////////////
    // File 
    QGroupBox* groupFile = new QGroupBox(&widget);
    groupFile->setTitle(QObject::tr("File"));
    QFormLayout* fileLayout = new QFormLayout(groupFile);
    fileLayout->setContentsMargins(2, 2, 2, 2); // setMargin(2);
    fileLayout->setSpacing(2);

    QHBoxLayout* rowLayoutFile = new QHBoxLayout();
    fileLayout->addRow(rowLayoutFile);
    QCommandLinkButton* openFullScene = new QCommandLinkButton();
    openFullScene->setText(QObject::tr("Open Scene"));
    openFullScene->setIcon(QIcon(":/res/add_fromfile_32.png"));
    openFullScene->setIconSize(QSize(32, 32));
    rowLayoutFile->addWidget(openFullScene);
    QObject::connect(openFullScene, SIGNAL(released()), pOpenScene, SLOT(openModel()));
    fileLayout->addRow(rowLayoutFile);

    ///////////////////////////////////////////////////////////////////////////
    // Explode
    QFontMetrics fm(pOpenScene->font());
    QRect rcFont = fm.boundingRect('X');
    int heightButton = (rcFont.height() + rcFont.width()) + 4;
    QGroupBox* groupExpl = pOpenScene->createGroupExplode(widget, heightButton, "View");
    ///////////////////////////////////////////////////////////////////////////
    // add
    vLayout->addWidget(groupFile, 0, Qt::AlignTop);
    vLayout->addWidget(groupExpl, 0, Qt::AlignTop);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
