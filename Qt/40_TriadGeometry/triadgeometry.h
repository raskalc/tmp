#ifndef __TRIADGEOMETRY_H
#define __TRIADGEOMETRY_H

#include <qt_openglwidget.h>
#include <QPushButton>
#include <QBoxLayout>
#include <QSlider>
#include <QGroupBox>

using namespace VSN;

/* TriadGeometryWidget */
class TriadGeometryWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit TriadGeometryWidget(QWidget* parent = nullptr);
    Experiment::TriadRep* getTriad();
private:
    void createScene();
private:
    virtual void initializeGL() override;
private:
    Experiment::TriadRep* m_triad;
    SelectionManagerPtr m_ptrSelectManager;
private:
    Q_DISABLE_COPY(TriadGeometryWidget);
};

/* TriadControls */
class TriadControls : public QVBoxLayout
{
    Q_OBJECT
public:
    explicit TriadControls(Experiment::TriadRep& triad);
Q_SIGNALS:
    void triadChanged();
private Q_SLOTS:
    void updateTriad();
private:
    QPushButton* createCheckableButton(const QString& text, bool initValue);
    QHBoxLayout* createSlider(QSlider*& pSlider, const QString& text, int minValue, int maxValue, int initValue);
    QGroupBox* createSeparator(const QString& text);
    void createControls();
private:
    static const int m_toFloatCoef = 10;
    Experiment::TriadRep& m_triad;

    QPushButton* m_buttonVolumeStyle;

    QPushButton* m_buttonAxisX;
    QPushButton* m_buttonAxisY;
    QPushButton* m_buttonAxisZ;
    QPushButton* m_buttonOriginBall;

    QPushButton* m_buttonOrientation;

    QPushButton* m_buttonAxisLabelX;
    QPushButton* m_buttonAxisLabelY;
    QPushButton* m_buttonAxisLabelZ;

    QSlider* m_sliderAxisXColor;
    QSlider* m_sliderAxisYColor;
    QSlider* m_sliderAxisZColor;
    QSlider* m_sliderBallColor;

    QSlider* m_sliderAxisLength;
    QSlider* m_sliderAxisRadius;
    QSlider* m_sliderHeadLength;
    QSlider* m_sliderHeadRadius;
    QSlider* m_sliderBallRadius;
    QSlider* m_sliderLabelScale;
private:
    Q_DISABLE_COPY(TriadControls);
};

#endif // __TRIADGEOMETRY_H
