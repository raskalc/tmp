#ifndef __GrabImage_H
#define __GrabImage_H

#include <model_entity.h>
#include <vsn_constructrectanglegeometry.h>
#include <vsn_vision.h>
#include <scenegenerator.h>
#include <qt_openglwidget.h>
#include <qlabel.h>
#include <vsn_specialwidgets.h>
#include <vsn_vision.h>



using namespace VSN;

class PrGrabFrameImage : public Essence
{
    VSN_OBJECT(PrGrabFrameImage);
public:
    /// \ru Конструктор. \en NO TRANSLATION. \~ 
    PrGrabFrameImage(GraphicsScene* pGraphicsScene, Node* parent = nullptr);
    /// \ru Деструктор. \en Destructor. \~ 
    virtual ~PrGrabFrameImage();
public:
    PointI GetBeginPoint();
    PointI GetEndPoint();
public:
    VSN_SIGNAL(Public, signalActivated, void signalActivated())
    VSN_SIGNAL(Public, signalDeactivated, void signalDeactivated())
protected:
    /// \ru Слот принимает события от манипулятора мышь. \en NO TRANSLATION. \~
    VSN_SLOT(Protected, slotMouseMove, void slotMouseMove(MouseEventObject* pMouse))
    /// \ru Слот принимает события от манипулятора мышь. \en The slot takes events from the manipulator mouse. \~
    VSN_SLOT(Protected, slotMouseDown, void slotMouseDown(MouseEventObject* pMouse))
    /// \ru Слот принимает события от манипулятора мышь. \en The slot takes events from the manipulator mouse. \~
    VSN_SLOT(Protected, slotMouseUp, void slotMouseUp(MouseEventObject* pMouse))
private:
    RectangleWidget* m_pRectWidget;
    MouseEventHandler* m_pMouseHandler;
    MouseDevice* m_pMouseDevice;
    Command* m_pActiveMouseButtonCommand;
    InputCommand* m_pActiveMouseButtonInput;
    CommandContainer* m_pCommandContainer;
    GraphicsScene* m_pGraphicsScene;
    PointI m_pntBegin;
    PointI m_pntEnd;
    bool m_bIsActive;
    bool m_pSuspend;
};


/* GrabImage */
class GrabImage : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit GrabImage();
    virtual ~GrabImage();
public:
    inline bool isValid() const;
public Q_SLOTS:
    void toImage();
    void changeColor();
    void changImage();
    void setEnableRect(bool bValue);
    void initCamera();
    void resetCamera();
public slots:
    void checkVW(int state);
    void checkSW(int state);
    void activated(int state);
    void activatedCurentSize(int nIndex);
    void changedWidth(int value);
    void changedHeight(int value);
    void slotModify();
    void checkAspectRatio(int state);
protected:
    virtual void initializeGL();
protected:
    void slotFinishBuildRep();
    void slotBuildAllCompleted();
    void slotgrabFrameImage();
    void slotDeactivated();
private:
    Image  ConvertToImage(const QImage& srcImage);
private:
    SPtr<MbModel> m_model;
    SceneGenerator* m_pSceneGenerator;
    SnapshotSettings m_settings;
    Image* m_pImg;
    PrGrabFrameImage* m_pProcessCamera;
#if 0  //Enable scenewidget
    SceneWidget*      m_pSceneW;
    MoveWidgetProcess* m_process;
    ModelCoordLocator* m_pLocator;
#endif
public:
    QLabel m_imagelabel;
    QVector<QSize> m_predefinedSizes;
    QSize m_curImageSize;
    QImage m_image;
};

inline bool GrabImage::isValid() const { return m_model != nullptr; }

#endif // __GrabImage_H
