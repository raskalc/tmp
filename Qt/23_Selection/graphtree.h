#ifndef __GRAPHTREE_H
#define __GRAPHTREE_H

#include <QTreeWidget>
#include <qt_openglwidget.h>

using namespace VSN;

/* TreeObjectItem */
class TreeObjectItem : public QTreeWidgetItem
{
public:
    TreeObjectItem(SceneSegment* object);
    TreeObjectItem(SceneSegment* object, QTreeWidgetItem *parent);
    TreeObjectItem(const TreeObjectItem& other);
    virtual ~TreeObjectItem();
public:
    SceneSegment* object() const;
    TreeObjectItem& operator = (const TreeObjectItem& other);
protected:
    SceneSegment* m_pObject;
};

class Selection;
/* GraphTreeView */
class GraphTreeView : public QTreeWidget, public Object 
{
    Q_OBJECT
    VSN_OBJECT(GraphTreeView)
public:
    GraphTreeView(Selection* pWidget, QWidget* parent = nullptr);
    virtual ~GraphTreeView();
public:
    TreeObjectItem* findItemByObject(const SceneSegment* object) const;
Q_SIGNALS:
    void signalTreeSelectionChanged(const std::vector<uint>& listObject);
    void signalTreeShowHideChanged(const std::list<SceneSegment*>& listObject);
public Q_SLOTS:
    void slotTreeSelectionChanged();
    void slotAppendItem(SceneSegment* pObject, SceneSegment* pParent);
    void slotChangedNameObject(const SceneSegment* object);
protected:
    Selection* m_pWidget;
    QMap<SceneSegment*, TreeObjectItem*> m_hashItems;
private:
    Q_DISABLE_COPY(GraphTreeView)
};

#endif // __GRAPHTREE_H
