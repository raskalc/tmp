#include <QApplication>
#include <QSurfaceFormat>
#include <QMainWindow>
#include <QToolBar>
#include <QDockWidget>

#include <vsn_application.h>

#include "cdetectorwidget.h"

#include <last.h>

static QSize sizeIcons = QSize(32, 32);

//----------------------------------------------------------------------------
// 
// ---
static void createCommandActions(QWidget* pOpenScene, QToolBar* commandBar, QWidget* parent)
{
    QAction* pSelectAction = new QAction(QIcon(":/res/proc_select_32.png"), QObject::tr("&Select"), parent);
    pSelectAction->setProperty("Commands", QVariant((int)CDetectorSceneWidget::Select));
    pSelectAction->setPriority(QAction::LowPriority);
    pSelectAction->setShortcut(QKeySequence::Cancel);
    parent->addAction(pSelectAction);
    commandBar->addAction(pSelectAction);
    pSelectAction->setCheckable(true);
    QObject::connect(pSelectAction, SIGNAL(triggered()), pOpenScene, SLOT(viewCommands()));
    
    QAction* pOkAction = new QAction(QIcon(":/res/proc_ok_32.png"), QObject::tr("&Comfirm"), parent);
    pOkAction->setProperty("Commands", QVariant((int)CDetectorSceneWidget::Comfirm));
    parent->addAction(pOkAction);
    commandBar->addAction(pOkAction);
    QObject::connect(pOkAction, SIGNAL(triggered()), pOpenScene, SLOT(viewCommands()));

    commandBar->addSeparator();

    QAction* pInsertAction = new QAction(QIcon(":/res/proc_insert_32.png"), QObject::tr("&Insert"), parent);
    pInsertAction->setProperty("Commands", QVariant((int)CDetectorSceneWidget::InsertItem));
    parent->addAction(pInsertAction);
    commandBar->addAction(pInsertAction);
    pInsertAction->setCheckable(true);
    QObject::connect(pInsertAction, SIGNAL(triggered()), pOpenScene, SLOT(viewCommands()));

    commandBar->addSeparator();

    // Сказать спасибо Инне за иконки!
    QAction* pDistanceAction = new QAction(QIcon(":/res/proc_measure_64.png"), QObject::tr("&DistanceMeasure"), parent);
    pDistanceAction->setProperty("Commands", QVariant((int)CDetectorSceneWidget::DistanceMeasure));
    parent->addAction(pDistanceAction);
    commandBar->addAction(pDistanceAction);
    pDistanceAction->setCheckable(true);
    QObject::connect(pDistanceAction, SIGNAL(triggered()), pOpenScene, SLOT(viewCommands()));

    commandBar->addSeparator();

    QAction* pCollisionsAction = new QAction(QIcon(":/res/proc_collision_64.png"), QObject::tr("&CheckCollisions"), parent);
    pCollisionsAction->setProperty("Commands", QVariant((int)CDetectorSceneWidget::CheckCollisions));
    parent->addAction(pCollisionsAction);
    commandBar->addAction(pCollisionsAction);
    pCollisionsAction->setCheckable(true);
    QObject::connect(pCollisionsAction, SIGNAL(triggered()), pOpenScene, SLOT(viewCommands()));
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
    app.setApplicationName("Collision Detector");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    CDetectorSceneWidget* pOpenScene = new CDetectorSceneWidget();
    pOpenScene->setMinimumSize(QSize(200, 100));
    pOpenScene->headToolbar();

    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QStringLiteral("Collision Detector"));
    mainWindow.setCentralWidget(pOpenScene);
    // Create commandBar
    QToolBar* commandBar = new QToolBar();
    commandBar->setBaseSize(sizeIcons);
    ::createCommandActions(pOpenScene, commandBar, &mainWindow);
    mainWindow.addToolBar(Qt::LeftToolBarArea, commandBar);

    QDockWidget* pDockOutputJournal = new QDockWidget(QObject::tr("Collision Detector Info Output"));
    pDockOutputJournal->setFeatures(QDockWidget::NoDockWidgetFeatures);
    pDockOutputJournal->setWidget(pOpenScene->textEdit());
    mainWindow.addDockWidget(Qt::RightDockWidgetArea, pDockOutputJournal);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
