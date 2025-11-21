#include <QApplication>
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
#include <QDesktopWidget>
#endif
#include <QSettings>
#include <QMenuBar>
#include <QFileDialog>
#include <QStatusBar>
#include <QMdiSubWindow>
#include <QCloseEvent>
#include <QToolBar>

#include "resource.h"
#include "scenewidget.h"
#include "mainwindow.h"

#include <last.h>

static inline QString recentFilesKey() { return QStringLiteral("recentFileList"); }
static inline QString fileKey()        { return QStringLiteral("file"); }

static QStringList readRecentFiles(QSettings& settings)
{
    QStringList result;
    const int count = settings.beginReadArray(recentFilesKey());
    for (int i = 0; i < count; ++i) {
        settings.setArrayIndex(i);
        result.append(settings.value(fileKey()).toString());
    }
    settings.endArray();
    return result;
}

//----------------------------------------------------------------------------
// 
// ---
MainWindow::MainWindow() 
    : QMainWindow()
    , m_workspaceTabs(true)
    , m_mdiArea(new QMdiArea(this))
{
    createStandardActions();
    createOrientationActions();
    createRenderModeActions();
    createWindowActions();

    createMenuBar();
    createToolBars();
    createStatusBar();
    createDockWidgets();

    m_mdiArea->setViewMode(QMdiArea::TabbedView);
    m_mdiArea->setTabsClosable(true);
    m_mdiArea->setTabsMovable(true);
//    m_mdiArea->setDocumentMode(true);

    m_mdiArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_mdiArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setCentralWidget(m_mdiArea);

    readSettings();
    setUnifiedTitleAndToolBarOnMac(true);

    updateMenus(nullptr);
    updateOrientation(nullptr);
    updateRenderMode(nullptr);
    updateWindowMenu(nullptr);
}

//----------------------------------------------------------------------------
// 
// ---
MainWindow::~MainWindow()
{
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::fileNew()
{
    GraphicSceneWidget* child = createMdiChild();
    child->newFile();
    child->show();
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::open()
{
    const QString lastUserPath;
    QStringList filters = Res::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    const QStringList files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters);
#else 
    const QStringList files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (!files.isEmpty())
        openFiles(files);
}

//----------------------------------------------------------------------------
// 
// ---
bool MainWindow::openFiles(const QStringList& files)
{
    if (files.count() == 1)
    {
        QString fileName = files.at(0);
        if (QMdiSubWindow* existing = findMdiChild(fileName)) 
        {
            m_mdiArea->setActiveSubWindow(existing);
            return true;
        }
    }
    const bool succeeded = loadFiles(files);
    if (succeeded)
        statusBar()->showMessage(tr("File loaded"), 2000);
    return succeeded;
}

//----------------------------------------------------------------------------
// 
// ---
bool MainWindow::loadFiles(const QStringList& files)
{
    GraphicSceneWidget* child = createMdiChild();
    const bool succeeded = child->loadFiles(files);
    if (succeeded)
        child->show();
    else
        child->close();
    if (files.count() == 1)
    {
        QString fileName = files.at(0);
        MainWindow::prependToRecentFiles(fileName);
    }
    return succeeded;
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::save()
{
    if (activeMdiChild() && activeMdiChild()->save())
        statusBar()->showMessage(tr("File saved"), 2000);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::saveAs()
{
    GraphicSceneWidget* child = activeMdiChild();
    if (child && child->saveAs())
    {
        statusBar()->showMessage(tr("File saved"), 2000);
        MainWindow::prependToRecentFiles(child->currentFile());
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::updateRecentFileActions()
{
    QSettings settings(QCoreApplication::organizationName(), QCoreApplication::applicationName());

    const QStringList recentFiles = readRecentFiles(settings);
    const int count = qMin(int(MaxRecentFiles), recentFiles.size());
    int i = 0;
    for (; i < count; ++i) 
    {
        const QString fileName = QFileInfo(recentFiles.at(i)).fileName();
        m_actionRecentFile[i]->setText(tr("&%1 %2").arg(i + 1).arg(fileName));
        m_actionRecentFile[i]->setData(recentFiles.at(i));
        m_actionRecentFile[i]->setVisible(true);
    }
    for (; i < MaxRecentFiles; ++i)
        m_actionRecentFile[i]->setVisible(false);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::openRecentFile()
{
    if (const QAction* action = qobject_cast<const QAction*>(sender()))
    { 
        QStringList files;
        files.append(action->data().toString());
        openFiles(files);
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::viewOrientation()
{
    if (GraphicSceneWidget* activeChild = activeMdiChild())
    {
        QObject* button = sender();
        Orientation value = static_cast<Orientation>(button->property("Orientation").toInt());
        activeChild->graphicsView()->SetOrientationCamera(value, true);
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::viewRenderMode()
{
    if (GraphicSceneWidget* activeChild = activeMdiChild())
    {
        QObject* button = sender();
        RenderMode value = static_cast<RenderMode>(button->property("RenderMode").toInt());
        activeChild->graphicsView()->SetRenderMode(value);
        if (QMdiSubWindow* activeSubWindow = m_mdiArea->activeSubWindow())
            updateRenderMode(activeSubWindow);
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::workspaceChecked(bool check)
{
    if (m_workspaceTabs != check)
    {
        m_workspaceTabs = check;
        m_mdiArea->setViewMode(m_workspaceTabs ? QMdiArea::TabbedView : QMdiArea::SubWindowView);
        QMdiSubWindow* activeSubWindow = m_mdiArea->activeSubWindow();
        updateWindowMenu(activeSubWindow);
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createStandardActions()
{
    m_actionFileNew = new QAction(Res::createIcon(Res::Image_New), tr("&New"), this);
    m_actionFileNew->setPriority(QAction::LowPriority);
    m_actionFileNew->setShortcut(QKeySequence::New);
    m_actionFileNew->setStatusTip(tr("Create a new document"));
    m_actionFileNew->setToolTip(tr("New"));
    connect(m_actionFileNew, SIGNAL(triggered()), this, SLOT(fileNew()));

    m_actionOpenFile = new QAction(Res::createIcon(Res::Image_Open), tr("&Open..."), this);
    m_actionOpenFile->setShortcut(QKeySequence::Open);
    m_actionOpenFile->setToolTip(tr("Open"));
    m_actionOpenFile->setStatusTip(tr("Open an existing document"));
    connect(m_actionOpenFile, SIGNAL(triggered()), this, SLOT(open()));

    m_actionSaveFile = new QAction(Res::createIcon(Res::Image_Save), tr("&Save"), this);
    m_actionSaveFile->setShortcut(QKeySequence::Save);
    m_actionSaveFile->setToolTip(tr("Save"));
    m_actionSaveFile->setStatusTip(tr("Save the active document"));
    connect(m_actionSaveFile, SIGNAL(triggered()), this, SLOT(save()));

    m_actionSaveAsFile = new QAction(tr("Save &As..."), this);
    m_actionSaveAsFile->setShortcut(QKeySequence::SaveAs);
    m_actionSaveAsFile->setToolTip(tr("Save As"));
    m_actionSaveAsFile->setStatusTip(tr("Save the document under a new name"));
    connect(m_actionSaveAsFile, SIGNAL(triggered()), this, SLOT(saveAs()));

    m_actionAppExit = new QAction(tr("E&xit"), this);
    m_actionAppExit->setShortcut(tr("Alt+F4"));
    connect(m_actionAppExit, SIGNAL(triggered()), this, SLOT(close()));

    connect(m_mdiArea, &QMdiArea::subWindowActivated, this, &MainWindow::updateMenus);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createOrientationActions()
{
    // 1
    m_actionViewFront = new QAction(Res::createIcon(Res::Image_ViewFront), tr("Front"), this);
    m_actionViewFront->setProperty("Orientation", QVariant((int)Orientation::Front));
    connect(m_actionViewFront, SIGNAL(triggered()), this, SLOT(viewOrientation()));
    // 2
    m_actionViewBack = new QAction(Res::createIcon(Res::Image_ViewBack), tr("Back"), this);
    m_actionViewBack->setProperty("Orientation", QVariant((int)Orientation::Rear));
    connect(m_actionViewBack, SIGNAL(triggered()), this, SLOT(viewOrientation()));
    // 3
    m_actionViewTop = new QAction(Res::createIcon(Res::Image_ViewTop), tr("Top"), this);
    m_actionViewTop->setProperty("Orientation", QVariant((int)Orientation::Up));
    connect(m_actionViewTop, SIGNAL(triggered()), this, SLOT(viewOrientation()));

    // 4
    m_actionViewBottom = new QAction(Res::createIcon(Res::Image_ViewBottom), tr("Bottom"), this);
    m_actionViewBottom->setProperty("Orientation", QVariant((int)Orientation::Down));
    connect(m_actionViewBottom, SIGNAL(triggered()), this, SLOT(viewOrientation()));
    // 5
    m_actionViewLeft = new QAction(Res::createIcon(Res::Image_ViewLeft), tr("Left"), this);
    m_actionViewLeft->setProperty("Orientation", QVariant((int)Orientation::Left));
    connect(m_actionViewLeft, SIGNAL(triggered()), this, SLOT(viewOrientation()));
    // 6
    m_actionViewRight = new QAction(Res::createIcon(Res::Image_ViewRight), tr("Right"), this);
    m_actionViewRight->setProperty("Orientation", QVariant((int)Orientation::Right));
    connect(m_actionViewRight, SIGNAL(triggered()), this, SLOT(viewOrientation()));
    // 7
    m_actionViewIsometry_x = new QAction(Res::createIcon(Res::Image_ViewIsometry_x), tr("Isometry"), this);
    m_actionViewIsometry_x->setProperty("Orientation", QVariant((int)Orientation::IsoXYZ));
    connect(m_actionViewIsometry_x, SIGNAL(triggered()), this, SLOT(viewOrientation()));

    connect(m_mdiArea, &QMdiArea::subWindowActivated, this, &MainWindow::updateOrientation);
    updateOrientation(nullptr);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createRenderModeActions()
{
    m_actionViewShadedWireframe = new QAction(Res::createIcon(Res::Image_ViewShadedWireframe), tr("Shaded wireframe"), this);
    m_actionViewShadedWireframe->setCheckable(true);
    m_actionViewShadedWireframe->setProperty("RenderMode", QVariant((int)RenderMode::rm_ShadedWithEdges));
    connect(m_actionViewShadedWireframe, SIGNAL(triggered()), this, SLOT(viewRenderMode()));

    m_actionViewShaded = new QAction(Res::createIcon(Res::Image_ViewShaded), tr("Shaded"), this);
    m_actionViewShaded->setCheckable(true);
    m_actionViewShaded->setProperty("RenderMode", QVariant((int)RenderMode::rm_Shaded));
    connect(m_actionViewShaded, SIGNAL(triggered()), this, SLOT(viewRenderMode()));

    m_actionViewWireframe = new QAction(Res::createIcon(Res::Image_ViewWireframe), tr("Wireframe"), this);
    m_actionViewWireframe->setCheckable(true);
    m_actionViewWireframe->setProperty("RenderMode", QVariant((int)RenderMode::rm_Wireframe));
    connect(m_actionViewWireframe, SIGNAL(triggered()), this, SLOT(viewRenderMode()));

    m_actionViewWirefrmquad = new QAction(Res::createIcon(Res::Image_ViewWirefrmquad), tr("Wirefrm quad"), this);
    m_actionViewWirefrmquad->setCheckable(true);
    m_actionViewWirefrmquad->setProperty("RenderMode", QVariant((int)RenderMode::rm_WireframeQuadrangle));
    connect(m_actionViewWirefrmquad, SIGNAL(triggered()), this, SLOT(viewRenderMode()));

    m_actionViewHiddenremoved = new QAction(Res::createIcon(Res::Image_ViewHiddenremoved), tr("Hidden removed"), this);
    m_actionViewHiddenremoved->setCheckable(true);
    m_actionViewHiddenremoved->setProperty("RenderMode", QVariant((int)RenderMode::rm_HiddenLinesRemoved));
    connect(m_actionViewHiddenremoved, SIGNAL(triggered()), this, SLOT(viewRenderMode()));

    connect(m_mdiArea, &QMdiArea::subWindowActivated, this, &MainWindow::updateRenderMode);
    updateRenderMode(nullptr);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createWindowActions()
{
    m_actionWorkspace = new QAction(tr("&Workspace Tabs"), this);
    m_actionWorkspace->setCheckable(true);
    connect(m_actionWorkspace, SIGNAL(triggered(bool)), this, SLOT(workspaceChecked(bool)));

    m_actionTile = new QAction(tr("&Tile"), this);
    m_actionTile->setStatusTip(tr("Tile the windows"));
    connect(m_actionTile, SIGNAL(triggered()), m_mdiArea, SLOT(tileSubWindows()));

    m_actionCascade = new QAction(tr("&Cascade"), this);
    m_actionCascade->setStatusTip(tr("Cascade the windows"));
    connect(m_actionCascade, SIGNAL(triggered()), m_mdiArea, SLOT(cascadeSubWindows()));

    m_actionNext = new QAction(tr("Ne&xt"), this);
    m_actionNext->setShortcuts(QKeySequence::NextChild);
    m_actionNext->setStatusTip(tr("Move the focus to the next window"));
    connect(m_actionNext, SIGNAL(triggered()), m_mdiArea, SLOT(activateNextSubWindow()));

    m_actionPrevious = new QAction(tr("Pre&vious"), this);
    m_actionPrevious->setShortcuts(QKeySequence::PreviousChild);
    m_actionPrevious->setStatusTip(tr("Move the focus to the previous "
        "window"));
    connect(m_actionPrevious, SIGNAL(triggered()), m_mdiArea, SLOT(activatePreviousSubWindow()));

    m_actionCloseAllTabs = new QAction(tr("Close &All Tabs"), this);
    m_actionCloseAllTabs->setStatusTip(tr("Close all the tabs"));
    connect(m_actionCloseAllTabs, SIGNAL(triggered()), m_mdiArea, SLOT(closeAllSubWindows()));

    m_actionClose = new QAction(tr("Cl&ose"), this);
    m_actionClose->setStatusTip(tr("Close the active window"));
    connect(m_actionClose, &QAction::triggered, m_mdiArea, &QMdiArea::closeActiveSubWindow);

    m_actionWindowMenuSeparator = new QAction(this);
    m_actionWindowMenuSeparator->setSeparator(true);

    connect(m_mdiArea, &QMdiArea::subWindowActivated, this, &MainWindow::updateWindowMenu);
    updateWindowMenu(nullptr);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createMenuBar()
{
    QMenuBar* pMenuBar = menuBar();
    Q_ASSERT(pMenuBar != nullptr);
    createMenuFile(pMenuBar->addMenu(tr("&File")));
    createMenuView(pMenuBar->addMenu(tr("&View")));
    m_windowMenu = pMenuBar->addMenu(tr("&Window"));
    connect(m_windowMenu, &QMenu::aboutToShow, this, &MainWindow::createMenuWindow);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createMenuFile(QMenu* pMenu)
{
    pMenu->addAction(m_actionFileNew);
    pMenu->addAction(m_actionOpenFile);
    pMenu->addSeparator();
    pMenu->addAction(m_actionSaveFile);
    pMenu->addAction(m_actionSaveAsFile);
    pMenu->addSeparator();

    QMenu* recentMenu = pMenu->addMenu(tr("Recent..."));
    connect(recentMenu, &QMenu::aboutToShow, this, &MainWindow::updateRecentFileActions);
    m_actionRecentFileSubMenu = recentMenu->menuAction();

    for (int i = 0; i < MaxRecentFiles; ++i) 
    {
        m_actionRecentFile[i] = recentMenu->addAction(QString(), this, &MainWindow::openRecentFile);
        m_actionRecentFile[i]->setVisible(false);
    }

    m_actionRecentFileSeparator = pMenu->addSeparator();
    pMenu->addAction(m_actionAppExit);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createMenuView(QMenu* pMenu)
{
    QMenu* menuRenderMode = pMenu->addMenu(tr("Render Mode"));
    menuRenderMode->addAction(m_actionViewShadedWireframe);
    menuRenderMode->addAction(m_actionViewShaded);
    menuRenderMode->addAction(m_actionViewWireframe);
    menuRenderMode->addAction(m_actionViewWirefrmquad);
    menuRenderMode->addAction(m_actionViewHiddenremoved);
    pMenu->addMenu(menuRenderMode);

    QMenu* menuOrientation = pMenu->addMenu(tr("Orientation"));
    menuOrientation->addAction(m_actionViewFront);
    menuOrientation->addAction(m_actionViewBack);
    menuOrientation->addAction(m_actionViewTop);
    menuOrientation->addAction(m_actionViewBottom);
    menuOrientation->addAction(m_actionViewLeft);
    menuOrientation->addAction(m_actionViewRight);
    menuOrientation->addSeparator();
    menuOrientation->addAction(m_actionViewIsometry_x);

    pMenu->addMenu(menuOrientation);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createMenuWindow()
{
    m_windowMenu->clear();
    m_windowMenu->addAction(m_actionWorkspace);
    m_windowMenu->addSeparator();
    m_windowMenu->addAction(m_actionClose);
    m_windowMenu->addAction(m_actionCloseAllTabs);
    m_windowMenu->addSeparator();
    m_windowMenu->addAction(m_actionTile);
    m_windowMenu->addAction(m_actionCascade);
    m_windowMenu->addSeparator();
    m_windowMenu->addAction(m_actionNext);
    m_windowMenu->addAction(m_actionPrevious);
    m_windowMenu->addAction(m_actionWindowMenuSeparator);

    QList<QMdiSubWindow*> windows = m_mdiArea->subWindowList();
    m_actionWindowMenuSeparator->setVisible(!windows.isEmpty());

    for (int i = 0; i < windows.size(); ++i) 
    {
        QMdiSubWindow* mdiSubWindow = windows.at(i);
        GraphicSceneWidget* child = qobject_cast<GraphicSceneWidget*>(mdiSubWindow->widget());

        QString text;
        if (i < 9) 
            text = tr("&%1 %2").arg(i + 1).arg(child->userFriendlyCurrentFile());
        else 
            text = tr("%1 %2").arg(i + 1).arg(child->userFriendlyCurrentFile());

        QAction* action = m_windowMenu->addAction(text, mdiSubWindow, [this, mdiSubWindow]() {
            m_mdiArea->setActiveSubWindow(mdiSubWindow);
            });
        action->setCheckable(true);
        action->setChecked(child == activeMdiChild());
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createToolBars()
{
    QToolBar* standardToolBar = new QToolBar(this);
    standardToolBar->setObjectName("vsn_id_standard_tool_bar");
    standardToolBar->addAction(m_actionFileNew);
    standardToolBar->addAction(m_actionOpenFile);
    standardToolBar->addAction(m_actionSaveFile);
    addToolBar(Qt::TopToolBarArea, standardToolBar);

    QToolBar* renderModeToolBar = new QToolBar(this);
    renderModeToolBar->setObjectName("vsn_id_render_mode_tool_bar");
    renderModeToolBar->addAction(m_actionViewShadedWireframe);
    renderModeToolBar->addAction(m_actionViewShaded);
    renderModeToolBar->addAction(m_actionViewWireframe);
    renderModeToolBar->addAction(m_actionViewWirefrmquad);
    renderModeToolBar->addAction(m_actionViewHiddenremoved);
    addToolBar(Qt::TopToolBarArea, renderModeToolBar);

    QToolBar* orientationToolBar = new QToolBar(this);
    orientationToolBar->setObjectName("vsn_id_orientation_tool_bar");
    orientationToolBar->addAction(m_actionViewFront);
    orientationToolBar->addAction(m_actionViewBack);
    orientationToolBar->addAction(m_actionViewTop);
    orientationToolBar->addAction(m_actionViewBottom);
    orientationToolBar->addAction(m_actionViewLeft);
    orientationToolBar->addAction(m_actionViewRight);
    orientationToolBar->addSeparator();
    orientationToolBar->addAction(m_actionViewIsometry_x);

    addToolBar(Qt::TopToolBarArea, orientationToolBar);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createStatusBar()
{
    statusBar()->showMessage(tr("Ready"));
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::createDockWidgets()
{
    m_dockModelTreeWidget = new QDockWidget(tr("Model Tree"), this);
    m_dockModelTreeWidget->setObjectName("vsn_id_model_tree");
    addDockWidget(Qt::LeftDockWidgetArea, m_dockModelTreeWidget);

    m_dockPropertyBrowserWidget = new QDockWidget(tr("Property Browser"), this);
    m_dockPropertyBrowserWidget->setObjectName("vsn_id_property_browser");
    addDockWidget(Qt::RightDockWidgetArea, m_dockPropertyBrowserWidget);

    connect(m_mdiArea, &QMdiArea::subWindowActivated, this, &MainWindow::updateModelTreeWidget);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::updateMenus(QMdiSubWindow* subWindow)
{
    bool enabled = subWindow != nullptr;
    m_actionSaveFile->setEnabled(enabled);
    m_actionSaveAsFile->setEnabled(enabled);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::updateOrientation(QMdiSubWindow* subWindow)
{
    bool enabled = subWindow != nullptr;
    m_actionViewFront->setEnabled(enabled);
    m_actionViewBack->setEnabled(enabled);
    m_actionViewTop->setEnabled(enabled);
    m_actionViewBottom->setEnabled(enabled);
    m_actionViewLeft->setEnabled(enabled);
    m_actionViewRight->setEnabled(enabled);
    m_actionViewIsometry_x->setEnabled(enabled);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::updateRenderMode(QMdiSubWindow* subWindow)
{
    Q_UNUSED(subWindow);
    GraphicSceneWidget* activeChild = activeMdiChild();
    if (activeChild != nullptr)
    {
        RenderMode mode = activeChild->graphicsView()->GetRenderMode();
        bool enabled = activeChild != nullptr;
        m_actionViewShadedWireframe->setChecked(mode == rm_ShadedWithEdges);
        m_actionViewShadedWireframe->setEnabled(enabled);

        m_actionViewShaded->setEnabled(enabled);
        m_actionViewShaded->setChecked(mode == rm_Shaded);

        m_actionViewWireframe->setEnabled(enabled);
        m_actionViewWireframe->setChecked(mode == rm_Wireframe);

        m_actionViewWirefrmquad->setEnabled(false);
        m_actionViewWirefrmquad->setChecked(mode == rm_WireframeQuadrangle);

        m_actionViewHiddenremoved->setEnabled(enabled);
        m_actionViewHiddenremoved->setChecked(mode == rm_HiddenLinesRemoved);
    }
    else
    {
        m_actionViewShadedWireframe->setEnabled(false);
        m_actionViewShadedWireframe->setChecked(false);
        m_actionViewShaded->setEnabled(false);
        m_actionViewShaded->setChecked(false);
        m_actionViewWireframe->setEnabled(false);
        m_actionViewWireframe->setChecked(false);
        m_actionViewWirefrmquad->setEnabled(false);
        m_actionViewWirefrmquad->setChecked(false);
        m_actionViewHiddenremoved->setEnabled(false);
        m_actionViewHiddenremoved->setChecked(false);
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::updateWindowMenu(QMdiSubWindow* subWindow)
{
    bool enabled = subWindow != nullptr;
    m_actionTile->setEnabled(enabled);
    m_actionCascade->setEnabled(enabled);
    m_actionNext->setEnabled(enabled);
    m_actionPrevious->setEnabled(enabled);
    m_actionCloseAllTabs->setEnabled(enabled);
    m_actionClose->setEnabled(enabled);
    m_actionWorkspace->setChecked(m_workspaceTabs);
    m_actionWindowMenuSeparator->setVisible(enabled);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::updateModelTreeWidget(QMdiSubWindow* subWindow)
{
    QList<QMdiSubWindow*> subWindows = m_mdiArea->subWindowList();
//    if (subWindow == nullptr && subWindows.isEmpty())
//        return;

    for (auto it : subWindows)
    {
        QMdiSubWindow* window = it;
        if (window == subWindow)
        {
            if (GraphicSceneWidget* sceneWidget = qobject_cast<GraphicSceneWidget*>(window->widget()))
            {
                ModelTree* tree = sceneWidget->modelTree();
                if (m_dockModelTreeWidget->widget() != tree)
                    m_dockModelTreeWidget->setWidget(tree);
                tree->setVisible(true);

                PropertyEditorWidget* treePropertyBrowser = sceneWidget->propertyEditor();
                if (m_dockPropertyBrowserWidget->widget() != treePropertyBrowser)
                    m_dockPropertyBrowserWidget->setWidget(treePropertyBrowser);
                treePropertyBrowser->setVisible(true);
            }
        }
        else if (GraphicSceneWidget* sceneWidget = qobject_cast<GraphicSceneWidget*>(window->widget()))
        {
            ModelTree* tree = sceneWidget->modelTree();
            tree->setParent(nullptr);
            tree->setVisible(false);

            PropertyEditorWidget* treePropertyBrowser = sceneWidget->propertyEditor();
            treePropertyBrowser->setParent(nullptr);
            treePropertyBrowser->setVisible(false);
        }
    }
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::closeEvent(QCloseEvent* event)
{
    m_mdiArea->closeAllSubWindows();
    if (m_mdiArea->currentSubWindow()) 
    {
        event->ignore();
    }
    else 
    {
        writeSettings();
        event->accept();
    }
}

//----------------------------------------------------------------------------
// 
// ---
GraphicSceneWidget* MainWindow::createMdiChild()
{
    GraphicSceneWidget* child = new GraphicSceneWidget;
    child->setMinimumSize(320, 200);
    m_mdiArea->addSubWindow(child);
    return child;
}

//----------------------------------------------------------------------------
// 
// ---
GraphicSceneWidget* MainWindow::activeMdiChild() const
{
    if (QMdiSubWindow* activeSubWindow = m_mdiArea->activeSubWindow())
        return qobject_cast<GraphicSceneWidget*>(activeSubWindow->widget());
    return nullptr;
}

//----------------------------------------------------------------------------
// 
// ---
QMdiSubWindow* MainWindow::findMdiChild(const QString& fileName) const
{
    QString canonicalFilePath = QFileInfo(fileName).canonicalFilePath();
    const QList<QMdiSubWindow*> subWindows = m_mdiArea->subWindowList();
    for (QMdiSubWindow* window : subWindows) 
    {
        GraphicSceneWidget* mdiChild = qobject_cast<GraphicSceneWidget*>(window->widget());
        if (mdiChild->currentFile() == canonicalFilePath)
            return window;
    }
    return nullptr;
}

static void writeRecentFiles(const QStringList& files, QSettings& settings)
{
    const int count = files.size();
    settings.beginWriteArray(recentFilesKey());
    for (int i = 0; i < count; ++i) {
        settings.setArrayIndex(i);
        settings.setValue(fileKey(), files.at(i));
    }
    settings.endArray();
}

//----------------------------------------------------------------------------
// 
// ---
bool MainWindow::hasRecentFiles()
{
    QSettings settings(QCoreApplication::organizationName(), QCoreApplication::applicationName());
    const int count = settings.beginReadArray(recentFilesKey());
    settings.endArray();
    return count > 0;
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::prependToRecentFiles(const QString& fileName)
{
    QSettings settings(QCoreApplication::organizationName(), QCoreApplication::applicationName());

    const QStringList oldRecentFiles = readRecentFiles(settings);
    QStringList recentFiles = oldRecentFiles;
    recentFiles.removeAll(fileName);
    recentFiles.prepend(fileName);
    if (oldRecentFiles != recentFiles)
        writeRecentFiles(recentFiles, settings);

    setRecentFilesVisible(!recentFiles.isEmpty());
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::setRecentFilesVisible(bool visible)
{
    m_actionRecentFileSubMenu->setVisible(visible);
    m_actionRecentFileSeparator->setVisible(visible);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::readSettings()
{
    QSettings settings(QCoreApplication::organizationName(), QCoreApplication::applicationName());
    QByteArray geo_data = settings.value("geometry", QByteArray()).toByteArray();
    bool result = restoreGeometry(geo_data);
    if (!result)
    {
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
        const QRect availableGeometry = QApplication::desktop()->availableGeometry(this);
        resize(availableGeometry.width() / 3, availableGeometry.height() / 2);
        move((availableGeometry.width() - width()) / 2, (availableGeometry.height() - height()) / 2);
#else
        static int factor = 3;
        const QRect availableGeometry = screen()->availableGeometry();
        resize(2 * availableGeometry.width() / factor, 2 * availableGeometry.height() / factor);
        move((availableGeometry.width() - width()) / 2, (availableGeometry.height() - height()) / 2);
#endif
    }

    QByteArray layout_data = settings.value("layout", QByteArray()).toByteArray();
    restoreState(layout_data);
}

//----------------------------------------------------------------------------
// 
// ---
void MainWindow::writeSettings()
{
    QSettings settings(QCoreApplication::organizationName(), QCoreApplication::applicationName());
    QByteArray geo_data = saveGeometry();
    settings.setValue("geometry", geo_data);

    QByteArray layout_data = saveState();
    settings.setValue("layout", layout_data);
}
