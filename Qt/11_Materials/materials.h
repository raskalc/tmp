#ifndef __MATERIALS_H
#define __MATERIALS_H

#include <scenegenerator.h>
#include <qt_openglwidget.h>
#include "ui_properties.h"

using namespace VSN;

/* MaterialsWidget */
class MaterialsWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit MaterialsWidget();
    virtual ~MaterialsWidget();
public:
    inline bool isValid() const;
protected:
    void slotFinishBuildRep();
Q_SIGNALS:
    void sceneLoaded();
private:
    virtual void initializeGL();
private:
    SPtr<MbModel> m_pModel;
    SceneGenerator* m_pSceneGenerator;
private:
    Q_DISABLE_COPY(MaterialsWidget);
};

inline bool MaterialsWidget::isValid() const 
{ return m_pModel != nullptr; }

/* PropertiesView */
class PropertiesView : public QWidget, public Object
{
    Q_OBJECT
public:
    explicit PropertiesView(QtVision::QtOpenGLSceneWidget* pGLWidget, QWidget* parent = nullptr);
protected:
    Color convertToColor(float val);
protected Q_SLOTS:
    void initParams();
    void colorChanged();
    void ambientChanged(int value = -1);
    void diffuseChanged(int value = -1);
    void specularityChanged(int value = -1);
    void emissionChanged(int value = -1);
    void shininessChanged(int value = -1);
    void transparencyChanged(int value = -1);
protected: // SLOTS
    void updateMaterialChanged(const Material&);
protected:
    virtual bool eventFilter(QObject *, QEvent *);
protected:
    Ui::PropertiesForm m_pPropsForm;
    QtVision::QtOpenGLSceneWidget* m_pGLWidget;
    Material* m_pMaterial;
    QColor m_color;
    int m_ambient;      // общий фон
    int m_diffuse;      // диффузия
    int m_specularity;  // зеркальность
    int m_shininess;    // блеск
    int m_transparency; // прозрачность
    int m_emission;     // излучение
};

#endif // __OPENGLWIDGET_H