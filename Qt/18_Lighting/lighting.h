#ifndef __VSN_PIXELCULLING_H
#define __VSN_PIXELCULLING_H

#include <QTableWidget>
#include <QCheckBox>
#include <QHBoxLayout>
#include <qlabel.h>
#include <QGroupBox>
#include <QComboBox>
#include <qt_openglwidget.h>
#include <vsn_widgetmodels.h>

using namespace VSN;

/* LightSource */
class Widget3DModelLight : public Widget3DModel
{
public:
    // Default constructor
    Widget3DModelLight( bool bStatic)
        : Widget3DModel()
        , m_bStatic(bStatic)
    {
    }
    virtual ~Widget3DModelLight() 
    {}
private:
    bool m_bStatic; 
protected:
    // Draw a sphere with OpenGL.
    virtual void Render(RenderContext& ctx, int state = 0)
    {
        if (!m_bStatic)
        {
            OpenGLContextInterface::GetCurrentContext()->oglPushMatrix();
            OpenGLContextInterface::GetCurrentContext()->oglLoadIdentity();
            Widget3DModel::Render(ctx, state);
            OpenGLContextInterface::GetCurrentContext()->oglPopMatrix();
        }
        else
            Widget3DModel::Render(ctx, state);
    }
};

/* ProcessLight */
class ProcessLight : public MoveWidgetProcess
{
    VSN_OBJECT(ProcessLight);
public:
    ProcessLight(Light* pLight, GraphicsScene* pScene, Node* owner = nullptr);
    virtual ~ProcessLight();
public:
    /// \ru Событие запуска процесса. \en . \~
    virtual void EvStart(const WidgetEvent & ev);
    /// \ru Событие перемещения виджета при помощи курсора мыши. \en . \~
    virtual void EvMove(const WidgetEvent & ev);
    /// \ru Событие остановки процесса. \en . \~
    virtual void EvStop() {};
public:
    // дополнительные сообщения
    virtual void EvHoverEnter(const WidgetEvent& ev) { VSN_UNUSED(ev); };
    virtual void EvHoverLeave() {};
    virtual void EvHoverMove(const WidgetEvent& ev) { VSN_UNUSED(ev); };
    virtual void EvMouseDown(const WidgetEvent& ev, int flags) { VSN_UNUSED(ev); VSN_UNUSED(flags); };
    virtual void EvMouseUp(const WidgetEvent& ev, int flags) { VSN_UNUSED(ev); VSN_UNUSED(flags); };
    virtual void EvMouseDblClick(const WidgetEvent& ev, int flags) { VSN_UNUSED(ev); VSN_UNUSED(flags); };
public:
    void InitWidget();
    void InitRotateWidget(bool bAngel);
    void setLight(Light* pLight);
public:
    VSN_SIGNAL(Public, valueXMainLightChanged, void valueXMainLightChanged(const QString& x), x)
    VSN_SIGNAL(Public, valueYMainLightChanged, void valueYMainLightChanged(const QString& y), y)
    VSN_SIGNAL(Public, valueZMainLightChanged, void valueZMainLightChanged(const QString& z), z)
    VSN_SIGNAL(Public, valueAMainLightChanged, void valueAMainLightChanged(const QString& A), A)
    VSN_SIGNAL(Public, valueBMainLightChanged, void valueBMainLightChanged(const QString& B), B)
private:
    std::unique_ptr<WidgetBase> m_pWidgetLight;
private:
    GraphicsScene* m_pScene;
    PointI m_touchPoint;
    Light* m_pLight;
private:
    double m_fAngel1=0;
    double m_fAngel2=0;
};

/* Lighting */
class Lighting : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(Lighting)
public:
    explicit Lighting(QWidget* pParent = nullptr);
    virtual ~Lighting();
public:
    void setLuminariesTable(QTableWidget* pLuminariesTable);
    void setAmbientLabel(QLabel* pAmbientLabel);
    void setDiffuseLabel(QLabel* pDiffuseLabel);
    void setSpecularLabel(QLabel* pSpecularLabel);
    void setGroupIntensityWidget(QWidget* pGroupIntensityWidget);
    void setGroupSpotWidget(QWidget* pGroupSpotWidget);
    void setComboBox(QComboBox* pComboBox);
protected:
    void createScene();
    bool canCreateLight() const;
Q_SIGNALS:
    void valueXMainLightChanged(const QString& x);
    void valueYMainLightChanged(const QString& y);
    void valueZMainLightChanged(const QString& z);
    void valueAMainLightChanged(const QString& A);
    void valueBMainLightChanged(const QString& B);
    void setEnabledDestroy(bool);
    void setEnabledCreate(bool);
    void setEnabledLight(bool);
    void setTypeLight(int);
    void setCheckStatic(bool);
public Q_SLOTS:
    void lightSelectionChanged();
    void renameTable(int row, int column);
    void typeLightChanged(int);
    void createNewLight();
    void destroyLight();
    void enabledLight(bool);
    void diffuseChanged();
    void ambientChanged();
    void specularChanged();
    void exponentChanged(int nValue);
    void constantChanged(int nValue);
    void linearChanged(int nValue);
    void quadraticChanged(int nValue);
    void angleValueChanged(double fValue);
    void dirXValueChanged(double fValue);
    void dirYValueChanged(double fValue);
    void dirZValueChanged(double fValue);
    void staticposition(bool bValue);
private:
    virtual void initializeGL();
private:
    void createColorImage(QLabel* pLabel, Color clr);
    QWidget* createCheckBoxWidget(Light* pLight);
protected:
    void fillLuminariesTable();
private:
    Light* m_pCurrentLight;
    QTableWidget* m_pLuminariesTable;
    QLabel* m_pAmbientLabel;
    QLabel* m_pDiffuseLabel;
    QLabel* m_pSpecularLabel;
    QWidget* m_pGroupIntensityWidget;
    QWidget* m_pGroupSpotWidget;
    QComboBox* m_pComboBox;
    std::map<QCheckBox*, Light*> m_lightAndCheckBox;
    bool m_bUpdateLuminariesTable;
    ProcessLight* m_contrLight;
private:
    Q_DISABLE_COPY(Lighting)
};

#endif // __VSN_PIXELCULLING_H
