#ifndef __HEIGHTMAP_H
#define __HEIGHTMAP_H

#include <qt_openglwidget.h>

class QListWidgetItem;

using namespace VSN;
///////////////////////////////////////////////////////////////////////////////
//
// Создание сцены из математических объектов
//
///////////////////////////////////////////////////////////////////////////////
class HeightMapWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit HeightMapWidget(QWidget* parent = nullptr);
private:
    void createScene();
private:
    virtual void initializeGL();
public: // slots vision group
    void OnHeightMapModified(unsigned char* dataHeight);
public Q_SLOTS:
    void currentImageChanged(QListWidgetItem *current, QListWidgetItem *previous);
private:
    HeightMapSurfaceRep* m_pHeightMapRep;
private:
    Q_DISABLE_COPY(HeightMapWidget);
};

#endif // __HEIGHTMAP_H
