#ifndef __REPLACEREP_H
#define __REPLACEREP_H

#include <QVBoxLayout>
#include <QCommandLinkButton>
#include <QComboBox>
#include <QCheckBox>
#include <qt_openglwidget.h>

#include <vsn_font.h>

using namespace VSN;

/* ModelSwitcher */
class ModelSwitcher : public QObject
{
    Q_OBJECT
public:
    ModelSwitcher(QObject* parent, QtVision::QtOpenGLSceneWidget* pGLWidget)
        : QObject(parent)
        , m_pGLWidget(pGLWidget)
        , m_pSceneSegment(nullptr)
    {
    }
public:
    void initScene();
    void initControls();
    QLayout* getLayout() { return m_layout; }
private Q_SLOTS:
    void changeRep();
private:
    void updateButtonText();
private:
    QCommandLinkButton* m_buttonInfo;
    QPushButton* m_buttonChangeRep;
    QVBoxLayout* m_layout;

    QtVision::QtOpenGLSceneWidget* m_pGLWidget;
    SceneSegment* m_pSceneSegment;
    int m_currentRep;
};

#endif /* __REPLACEREP_H */
