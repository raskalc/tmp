#ifndef __VSN_EXPLODEWIDGET_H
#define __VSN_EXPLODEWIDGET_H

#include <QListWidget>
#include <model_entity.h>
#include <scenegenerator.h>
#include <vsn_prcamerazoombox.h>
#include <vsn_mathgroupgeometry.h>
#include <vsn_mathgrouprepresentation.h>
#include <qt_openglwidget.h>

class ExplodeSimple;
class QSlider;
class QLabel;
class QVBoxLayout;

using namespace VSN;

/* ExplodeWidget */
class ExplodeWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(ExplodeWidget)
public:
    explicit ExplodeWidget(QWidget* parent = nullptr);
    virtual ~ExplodeWidget();
public:
    QTabWidget* createTabWidget();
public Q_SLOTS:
    void openModel();
    //void explodeToggled(bool check);
private:
    virtual void initializeGL();
    void loadFiles(const QStringList& files);
    void createScene();
    void setTabWidgetName(const QStringList& files);
Q_SIGNALS:
    void setVisibleProgress(bool);
    void buildProgress(int);
    void setProgressRange(int minimum, int maximum);
    void resetProgress();
public:
    VSN_SLOT(Public, slotFinishBuildRep, void slotFinishBuildRep())
private:
    SPtr<MbModel> m_pModel;
    SceneSegment* m_pSegmModel;
    SceneGenerator* m_pSceneGenerator;
    ExplodeSimple* m_pExplodeSimple;
    std::string m_modelPath;
private:
    Q_DISABLE_COPY(ExplodeWidget)
};

#endif // __VSN_EXPLODEWIDGET_H
