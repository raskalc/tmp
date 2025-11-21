#ifndef __VSN_MAINWINDOW_H
#define __VSN_MAINWINDOW_H

#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMainWindow>
#include <QDockWidget>

class GraphicSceneWidget;
/* MainWindow */
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow();
    ~MainWindow();
protected Q_SLOTS:
    void fileNew();
    void open();
    void save();
    void saveAs();
    void updateRecentFileActions();
    void openRecentFile();

    void viewOrientation();
    void viewRenderMode();
    void workspaceChecked(bool);

    void updateMenus(QMdiSubWindow* subWindow);
    void updateOrientation(QMdiSubWindow* subWindow);
    void updateRenderMode(QMdiSubWindow* subWindow);
    void updateWindowMenu(QMdiSubWindow* subWindow);
    void updateModelTreeWidget(QMdiSubWindow* subWindow);
    void createMenuWindow();
private:
    void createStandardActions();
    void createOrientationActions();
    void createRenderModeActions();
    void createWindowActions();
    void createMenuBar();
    void createMenuFile(QMenu* pMenu);
    void createMenuView(QMenu* pMenu);
    void createToolBars();
    void createStatusBar();
    void createDockWidgets();
    bool openFiles(const QStringList& files);
    bool loadFiles(const QStringList& files);
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    GraphicSceneWidget* createMdiChild();
    GraphicSceneWidget* activeMdiChild() const;
    QMdiSubWindow* findMdiChild(const QString& fileName) const;

    static bool hasRecentFiles();
    void prependToRecentFiles(const QString& fileName);
    void setRecentFilesVisible(bool visible);

    void readSettings();
    void writeSettings();
private:
    bool m_workspaceTabs;
    enum { MaxRecentFiles = 5 };
    QMdiArea* m_mdiArea;
    QMenu* m_windowMenu;
    QDockWidget* m_dockModelTreeWidget;
    QDockWidget* m_dockPropertyBrowserWidget;

    QAction*  m_actionFileNew;
    QAction*  m_actionOpenFile;
    QAction*  m_actionSaveFile;
    QAction*  m_actionSaveAsFile;
    QAction*  m_actionRecentFile[MaxRecentFiles];
    QAction*  m_actionRecentFileSeparator;
    QAction*  m_actionRecentFileSubMenu;
    QAction*  m_actionAppExit;

    QAction* m_actionViewShadedWireframe;
    QAction* m_actionViewShaded;
    QAction* m_actionViewWireframe;
    QAction* m_actionViewWirefrmquad;
    QAction* m_actionViewHiddenremoved;

    QAction* m_actionViewFront;
    QAction* m_actionViewBack;
    QAction* m_actionViewTop;
    QAction* m_actionViewBottom;
    QAction* m_actionViewLeft;
    QAction* m_actionViewRight;
    QAction* m_actionViewIsometry_x;

    QAction* m_actionWorkspace;
    QAction* m_actionTile;
    QAction* m_actionCascade;
    QAction* m_actionNext;
    QAction* m_actionPrevious;
    QAction* m_actionCloseAllTabs;
    QAction* m_actionClose;
    QAction* m_actionWindowMenuSeparator;
private:
    Q_DISABLE_COPY(MainWindow)
};

#endif // __VSN_MAINWINDOW_H
