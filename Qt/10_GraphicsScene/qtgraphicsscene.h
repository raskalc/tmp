#ifndef __QTGRAPHICSSCENE_H
#define __QTGRAPHICSSCENE_H

#include <vsn_vision.h>
#include <QGraphicsScene>
#include <vsn_graphicssceneengine.h>


class OpenGLWidget;
///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
class QtGraphicsScene : public QGraphicsScene
{
  Q_OBJECT
public:
    QtGraphicsScene(QWidget* parent = NULL);
    virtual ~QtGraphicsScene();
public:
    void SetSizeViewport(int width, int height);
public:
    virtual void drawBackground( QPainter* painter, const QRectF& rect );
Q_SIGNALS:
    void createSegment(SceneSegment* pObject, SceneSegment* pParent);
private:
    void initializeGL();
    void createObjects();
protected:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *event);
private:
    GraphicsSceneEngine* m_pSceneEngine;
    QGraphicsProxyWidget* m_pProxyWidget;
};

#endif /* __QTGRAPHICSSCENE_H */
                                                                                                                                            
