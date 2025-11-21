#ifndef __MATERIALS_H
#define __MATERIALS_H

#include <scenegenerator.h>
#include <qt_openglwidget.h>
#include "ui_properties.h"

using namespace VSN;

/* FaceMaterialsWidget */
class FaceMaterialsWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit FaceMaterialsWidget();
    virtual ~FaceMaterialsWidget();
public:
    inline bool isValid() const;
public Q_SLOTS:
    void applyMaterial();
protected:
    void slotFinishBuildRep();
    void slotItemSelectModified();
Q_SIGNALS:
    void sceneLoaded();
    void enabledChanged(bool enable);
    void selectionChanged(MbModel* pModel, InstSelectionItem& item);
private:
    virtual void initializeGL();
private:
    SPtr<MbModel> m_pModel;
    SelectionManagerPtr m_ptrSelectManager;
    SceneGenerator* m_pSceneGenerator;
private:
    Q_DISABLE_COPY(FaceMaterialsWidget);
};

inline bool FaceMaterialsWidget::isValid() const 
{ return m_pModel != nullptr; }

/* ViewLuminary */
class ViewLuminary : public QtVision::QtOpenGLSceneWidget
{
public:
    ViewLuminary(QWidget* pParent = nullptr);
public:
    void SetMaterial(Material* pMaterial);
private:
    virtual void initializeGL();
private:
    SceneSegment* m_pSegment;
private:
    Q_DISABLE_COPY(ViewLuminary);
};

/* Coefficient */
struct MaterialCoefficient
{
    int m_ambient = 60;       // общий фон
    int m_diffuse = 70;       // диффузия
    int m_specularity = 100;  // зеркальность
    int m_shininess = 80;     // блеск
    int m_transparency = 0; // прозрачность
    int m_emission = 15;     // излучение
};

/* PropertiesView */
class PropertiesView : public QWidget, public Object
{
    Q_OBJECT
public:
    explicit PropertiesView(QtVision::QtOpenGLSceneWidget* pGLWidget, QWidget* parent = nullptr);
    virtual ~PropertiesView();
protected:
    Color convertToColor(float val);
    void setFaceMaterial();
    void updateWidgetsValue();
public Q_SLOTS:
    void selectionChanged(MbModel* pModel, InstSelectionItem& item);
protected Q_SLOTS:
    void initParams();
    void applyPress();
    void colorChanged();
    void ambientChanged(int value = -1);
    void diffuseChanged(int value = -1);
    void specularityChanged(int value = -1);
    void emissionChanged(int value = -1);
    void shininessChanged(int value = -1);
    void transparencyChanged(int value = -1);
Q_SIGNALS:
    void applyMaterial();
protected:
    virtual bool eventFilter(QObject *, QEvent *);
protected:
    Ui::PropertiesForm m_pPropsForm;
    QtVision::QtOpenGLSceneWidget* m_pGLWidget;
    MbModel* m_pModel;
    InstSelectionItem* m_pCurrentItem;
    Material* m_pMaterial;
    Material* m_pCurrentMaterial;
    ViewLuminary* m_pLuminary;
    QPushButton* m_pApplyButton;
    QColor m_color;
    MaterialCoefficient m_coefficient;
    MaterialCoefficient m_defaultCoefficient;
private:
    Q_DISABLE_COPY(PropertiesView);
};

#endif // __OPENGLWIDGET_H