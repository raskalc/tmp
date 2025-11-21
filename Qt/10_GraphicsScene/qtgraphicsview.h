#ifndef __QTGRAPHICSVIEW_H
#define __QTGRAPHICSVIEW_H

#include <QTreeWidget>
#include <QGraphicsView>

#include <vsn_vision.h>

class OpenGLWidget;
/* QtGraphicsView */
class QtGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    QtGraphicsView();
    virtual ~QtGraphicsView();
protected:
    virtual void resizeEvent(QResizeEvent *event);
};

class GrTreeObjectItem;
///////////////////////////////////////////////////////////////////////////////
//
//
///////////////////////////////////////////////////////////////////////////////
class TreeSceneView : public QTreeWidget
{
    Q_OBJECT
public:
    TreeSceneView(QWidget* parent = NULL);
    virtual ~TreeSceneView();
public:
    GrTreeObjectItem* findItemByObject(const SceneSegment* object) const;
Q_SIGNALS:
    void signalTreeSelectionChanged(const std::vector<uint>& listObject);
    void signalTreeShowHideChanged(const std::list<SceneSegment*>& listObject);
public Q_SLOTS:
    void slotTreeSelectionChanged();
    void slotAppendItem(SceneSegment* pObject, SceneSegment* pParent);
    void slotChangedNameObject(const SceneSegment* object);
    void slotItemChanged(QTreeWidgetItem*, int);
protected:
    void updateStateBranches(QTreeWidgetItem* pItem, int column);
    void assessmentBranchChild(QTreeWidgetItem* pItem, int column);
    void assessmentBranchParent(QTreeWidgetItem* pItem, int column);
protected:
    QMap<SceneSegment*, GrTreeObjectItem*> m_hashItems;

private:
    Q_DISABLE_COPY(TreeSceneView)
};


#endif /* __QTGRAPHICSVIEW_H */
