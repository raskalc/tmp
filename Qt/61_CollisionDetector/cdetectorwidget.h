#ifndef __VSN_CDETECTORWIDGET_h
#define __VSN_CDETECTORWIDGET_h

#include <QAction>
#include <QTextEdit>
#include <qt_openglwidget.h>

#include <model.h>
#include <model_item.h>

VSN_USE_NAMESPACE

class PrBase;
class CollisionDetector;
class Reporter;

using CollisionDetectorPtr = std::shared_ptr<CollisionDetector>;
using CollisionDetectorConstPtr = std::shared_ptr<const CollisionDetector>;

///////////////////////////////////////////////////////////////////////////////
// 
// The main widget of the application.
//
///////////////////////////////////////////////////////////////////////////////
class CDetectorSceneWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(CDetectorSceneWidget)
public:
    explicit CDetectorSceneWidget(QWidget* parent = nullptr);
    virtual ~CDetectorSceneWidget();
public:
    enum Commands
    {
        None,
        Open,
        Save,
        Select,
        Cancel,
        Comfirm,
        // Input processes.
        InsertItem,
        Reposition,
        DistanceMeasure,
        CheckCollisions,
    };
public:
    QTextEdit* textEdit();
    SceneSegment* currentSegment() const { return m_pCurrentSeg; }
    SceneSegment* assemblySegment() const; // Get the main assembly node.
    SelectionManagerPtr selectManager() const { return m_pSelectManager; }
    void  rebuildScene();

    SPtr<MbModel> model() { return m_pModel; }
    CollisionDetectorPtr collisionDetector() { return m_pCollisionDetector; }
    CollisionDetectorConstPtr collisionDetector() const { return m_pCollisionDetector; }
public Q_SLOTS:
    QString openSelectModel();
    void viewCommands(Commands cmd = None);
protected:
    void loadModel();
    void saveModel();
public:
    void slotUpdateCommands();
public:
    VSN_SIGNAL(Public, signalCurrentObjectModified, void signalCurrentObjectModified(SceneSegment* pSegment), pSegment)
protected:
    void slotCurrentItemsModified(std::list<SelectionItem*>& oldItems, std::list<SelectionItem*>& newItems);
private:
    virtual void initializeGL();
    void delProcesses();
private:
    Reporter* m_pReporter;   // Collision detector log reporter.
    QTextEdit* m_pTextEdit;  // The text editor to output the log messages.
    QString m_fileName;
    SPtr<MbModel> m_pModel;
    PrBase* m_pCurrentProcess;
    std::vector<PrBase*> m_backgroundProcesses;
    SelectionManagerPtr m_pSelectManager;
    SceneSegment* m_pModelSeg;   // The root segment of the model. This node corresponds to m_pModel.
    SceneSegment* m_pCurrentSeg;
    CollisionDetectorPtr m_pCollisionDetector;  // The collision detector allows to measure distances and find collisions.
private:
    Q_DISABLE_COPY(CDetectorSceneWidget)
};

#endif // __VSN_CDETECTORWIDGET_h
