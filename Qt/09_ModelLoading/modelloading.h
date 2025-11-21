#ifndef __MODELLOADING_H
#define __MODELLOADING_H

#include <model_entity.h>
#include <scenegenerator.h>
#include <qt_openglwidget.h>

using namespace VSN;

#define VSN_SETTING_RELATIVE_ORBITPOINT 0

/* ModelLoading */
class ModelLoading : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit ModelLoading();
    virtual ~ModelLoading();
public:
    inline bool isValid() const;
    float smoothTransitionDuration() const;
protected:
    virtual void initializeGL();
protected:
    void slotFinishBuildRep();
    void slotBuildAllCompleted();
    void slotValueChanged(int);
#if VSN_SETTING_RELATIVE_ORBITPOINT
    void slotPrepareRotate(MbCartPoint3D&);
#endif
public slots:
    void slotSmoothTransitionChanged(bool state);
    void slotSmoothTransitionDurationChanged(double);
Q_SIGNALS:
    void buildMesh(bool);
    void setVisibleBar(bool);
    void resetBar();
    void progressBuild(int);
    void setRange(int minimum, int maximum);
public Q_SLOTS:
    void accuracyChanged(double);
private:
    SPtr<MbModel> m_model;
    SceneGenerator* m_pSceneGenerator;
};

// ---
inline bool ModelLoading::isValid() const { return m_model != nullptr; }

#endif // __MODELLOADING_H
