#ifndef __TEXTURE3D_H
#define __TEXTURE3D_H

#include <model_entity.h>
#include <scenegenerator.h>
#include <qt_openglwidget.h>

using namespace VSN;

/* Texture3DLoading */
class Texture3DLoading : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit Texture3DLoading();
    virtual ~Texture3DLoading();
public:
    inline bool isValid() const;
    float smoothTransitionDuration() const;

    int32_t GetWidthSamp3D() const;
    void SetWidthSamp3D(int32_t);

    bool GetUseRayIntegration() const;
    void SetUseRayIntegration(bool);

    float GetAlpha() const;
    void SetAlpha(float);
protected:
    virtual void initializeGL();
protected:
    void slotFinishBuildRep();
public slots:
    void slotSmoothTransitionChanged(bool state);
    void slotSmoothTransitionDurationChanged(double);
private:
    SPtr<MbModel> m_pModel;
    SceneGenerator* m_pSceneGenerator;

    class RenderPostProcess* m_pPostProcess;
    int32_t m_iWidthSamp3D = 1;
    bool m_bUseRayIntegration = true;
    float m_fAlpha = 0.01f;
};

inline bool Texture3DLoading::isValid() const { return m_pModel != nullptr; }

#endif // __TEXTURE3D_H
