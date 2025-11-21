#ifndef __VSN_CAMERAPROCESS_H
#define __VSN_CAMERAPROCESS_H

#include <qt_openglwidget.h>

using namespace VSN;

class CameraProcess;
/* CustomProcessView */
class CustomProcessView : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    // Default constructor.
    explicit CustomProcessView(QWidget* pParent = nullptr);
public:
    void createScene();
public Q_SLOTS:
    void slotSwitchRotateType(bool check);
private:
    virtual void initializeGL();
private:
    CameraProcess* m_pProcess;
private:
    Q_DISABLE_COPY(CustomProcessView);
};

/* CameraProcess - camera control process. */
class CameraProcess : public PrAbstractCamera
{
    VSN_OBJECT(CameraProcess);
public:
    // Default constructor.
    explicit CameraProcess(GraphicsView* pGraphicsView);
    // Destructor. 
    virtual ~CameraProcess();
public:
    enum RotateType
    {
        rotateAroundAxisUpVector,
        rotateAroundAxisX,
        rotateAroundAxisY,
        rotateAroundAxisZ,
    };
public:
    // Sets rotation type of the camera
    void SetRotateType(RotateType type) { m_rotateType = type; }
protected:
    // Rotates the camera around the given axis
    void RotateAroundAxis(const PointF& scrPnt, float dt = 1.0);
protected:
    // Activates the process
    virtual void Activate() final;
    // Deactivates the process
    virtual void Deactivate() final;
    /// \ru Обработка события перемещения мыши. \en Processes the mouse move event. \~
    virtual void MouseMove(float dt) final;
private:
    GraphicsView* m_pView;
    RotateType m_rotateType;        ///< Rotation around a specific axis
    float m_sign;                   ///< Rotation angle sign
    Point3DF m_rotationCenter;      ///< Rotation center
    Vector3DF m_oldVector;          ///< Previous state of mouse position.
private:
    Q_DISABLE_COPY(CameraProcess);
};

#endif // __VSN_CAMERAPROCESS_H
