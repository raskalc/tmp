#include "modeltree.h"

#include <last.h>

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::TreeObjectItem(SceneSegment* segment, const MbModel* model)
    : m_model(model)
    , m_item(nullptr)
    , m_segment(segment)
{
    QString strName(segment->GetObjectName().c_str());
    strName += " ID -";
    strName += QString::number(segment->GetUniqueKey().GetKey());
    setText(0, strName);
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::TreeObjectItem(SceneSegment* segment, const MbItem* item)
    : m_model(nullptr)
    , m_item(item)
    , m_segment(segment)
{
    QString strName(segment->GetObjectName().c_str());
    strName += " ID -";
    strName += QString::number(segment->GetUniqueKey().GetKey());
    setText(0, strName);
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::TreeObjectItem(const TreeObjectItem& other)
    : QTreeWidgetItem(other)
    , m_model(other.m_model)
    , m_item(other.m_item)
    , m_segment(other.m_segment)
{
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::~TreeObjectItem()
{
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem& TreeObjectItem::operator = (const TreeObjectItem& other)
{
    if (this != &other)
    {
        QTreeWidgetItem::operator = (other);
        m_model = other.m_model;
        m_item = other.m_item;
        m_segment = other.m_segment;
    }
    return *this;
}

/* ModelTree */
ModelTree::ModelTree(QWidget* parent)
    : QTreeWidget(parent)
{
    setHeaderHidden(true);
    setRootIsDecorated(false);
    setUniformRowHeights(false);
    setSelectionMode(QAbstractItemView::SingleSelection);
}

//-----------------------------------------------------------------------------
//
// ---
ModelTree::~ModelTree()
{
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem* ModelTree::findItemByObject(const SceneSegment* object) const
{
    TreeObjectItem* item = m_hashItems.value((SceneSegment*)object);
    return item != nullptr ? item : (!m_hashItems.isEmpty() ? m_hashItems.first() : nullptr);
}

//-----------------------------------------------------------------------------
//
// ---
void ModelTree::slotAppendItem(SceneSegment* segment, SceneSegment* pParent,
        const MbModel* model, const MbItem* item, const MbItem* parentItem)
{
    VSN_UNUSED(parentItem);
    static bool bHasFirst = false;

//    QString strName(segment->GetObjectName().c_str());
//    if (strName == "Instance" || strName == "Assembly")
//        return;

    if (model != nullptr && segment != nullptr)
    {
        TreeObjectItem* pItem = new TreeObjectItem(segment, model);
        pItem->setIcon(0, QIcon(":res/root24x24.png"));
        m_hashItems.insert(segment, pItem);
        addTopLevelItem(pItem);
        pItem->setExpanded(true);
    }
    else if (pParent == nullptr)
    {
        TreeObjectItem* pItem = new TreeObjectItem(segment, item);
        pItem->setIcon(0, QIcon(":res/root24x24.png"));
        m_hashItems.insert(segment, pItem);
        addTopLevelItem(pItem);
        pItem->setExpanded(true);
    }
    else if (TreeObjectItem* pFindParent = findItemByObject(pParent))
    {
        TreeObjectItem* pItem = new TreeObjectItem(segment, item);
        pItem->setIcon(0, QIcon(":res/body24x24.png"));

        m_hashItems.insert(segment, pItem);

        pFindParent->addChild(pItem);
//        if (!bHasFirst)
//            pItem->setExpanded(true);
    }

    if (!bHasFirst && pParent)
        bHasFirst = true;

    if (this->parentWidget())
        QApplication::postEvent(this->parentWidget(), new QEvent(QEvent::LayoutRequest));
}

