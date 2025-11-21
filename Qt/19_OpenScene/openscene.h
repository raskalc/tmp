#ifndef __VSN_SCENEMODIFIER_H
#define __VSN_SCENEMODIFIER_H

#include <vsn_prcamerazoombox.h>
#include <scenegenerator.h>
#include <qt_openglwidget.h>

using namespace VSN;

#define SELECT_MANAGER 1
/* OpenScene */
class OpenScene : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(OpenScene)
public:
    explicit OpenScene(QWidget* parent = nullptr);
    virtual ~OpenScene();
public:
    enum ProcessType
    {
        ZoomBox = 1,
        Rotate  = 2,
    };
public:
    float smoothTransitionDuration() const;
public Q_SLOTS:
    void slotOpenModel();
    void slotSaveModel();
    void runProcessNavigation();
    void slotSmoothTransitionChanged(bool state);
    void slotSmoothTransitionDurationChanged(double);
    void slotCheckingBodies(int state);
private:
    virtual void initializeGL();
    void openModel();
    void reopenModel();
    void loadFiles(const QStringList& files);
    void createScene();
    void updateNavigation();
Q_SIGNALS:
    void setZoomBoxChecked(bool);
    void setRotateChecked(bool);
    void setVisibleProgress(bool);
    void buildProgress(int);
    void setProgressRange(int minimum, int maximum);
    void resetProgress();
public:
    VSN_SLOT(Public, slotFinishBuildRep, void slotFinishBuildRep())
    VSN_SLOT(Public, slotFinishProcessCamera, void slotFinishProcessCamera())
private:
    bool m_bCheckingBodies;
    QStringList m_files;
    SPtr<MbModel> m_ptrModel;
    SceneSegment* m_pSegModel;
    Process* m_pProcessCamera;
    SceneGenerator* m_pSceneGenerator;
#if SELECT_MANAGER
    SelectionManagerPtr m_ptrSelectManager;
#endif
private:
    Q_DISABLE_COPY(OpenScene)
};

#endif // __VSN_SCENEMODIFIER_H
