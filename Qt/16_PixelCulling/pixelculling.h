#ifndef __VSN_PIXELCULLING_H
#define __VSN_PIXELCULLING_H

#include <qt_openglwidget.h>

using namespace VSN;

/* PixelCulling */
class PixelCulling : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit PixelCulling(QWidget* pParent = nullptr);
public:
    int minimumObjectSize() const;
public:
    void createScene();
public slots:
    void slotMinimumObjectSizeChanged(int);
    void slotEnablePixelCullingChanged(bool);
    void slotOrientedBoundBoxChanged(int);
Q_SIGNALS:
    void valueSizeChanged(int);
private:
    virtual void initializeGL();
private:
    int m_valMinSize;
private:
    Q_DISABLE_COPY(PixelCulling)
};

#endif // __VSN_PIXELCULLING_H
