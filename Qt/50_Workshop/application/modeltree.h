#ifndef __VSN_MODELTREE_H
#define __VSN_MODELTREE_H

#include <QTreeWidget>

#include <model_item.h>
#include <model_entity.h>

#include <vsn_object.h>
#include <vsn_scenesegment.h>
#include <qt_openglwidget.h>

/* TreeObjectItem */
class TreeObjectItem : public QTreeWidgetItem
{
public:
    TreeObjectItem(SceneSegment* segment, const MbModel* model);
    TreeObjectItem(SceneSegment* segment, const MbItem* item);
    TreeObjectItem(const TreeObjectItem& other);
    virtual ~TreeObjectItem();
public:
    inline const MbModel* model() const { return m_model; }
    inline const MbItem* item() const { return m_item; }
    inline SceneSegment* segment() const { return m_segment; }
    TreeObjectItem& operator = (const TreeObjectItem& other);
protected:
    const MbModel* m_model;
    const MbItem* m_item;
    SceneSegment* m_segment;
};

/* ModelTree */
class ModelTree : public QTreeWidget, public Object
{
    Q_OBJECT
    VSN_OBJECT(ModelTree)
public:
    explicit ModelTree(QWidget* parent = nullptr);
    virtual ~ModelTree();
private:
    TreeObjectItem* findItemByObject(const SceneSegment* object) const;
public Q_SLOTS:
    void slotAppendItem(SceneSegment* pObject, SceneSegment* pParent, const MbModel* model, 
        const MbItem* item, const MbItem* parentItem);
private:
    QMap<SceneSegment*, TreeObjectItem*> m_hashItems;
private:
    Q_DISABLE_COPY(ModelTree)
};

#endif // __VSN_MODELTREE_H
