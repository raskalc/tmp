#include "graphtree.h"
#include "selection.h"
#include <last.h>

#define TEST_MATH_SIMPLENAME 0
//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::TreeObjectItem(SceneSegment* pObject)
    : m_pObject(pObject)
{
    QString strName(pObject->GetObjectName().c_str());
    strName += " ID - ";
    strName += QString::number(pObject->GetUniqueKey().GetKey());

#if TEST_MATH_SIMPLENAME
    NodeKey key = pObject->GetCustomKey();
    if (key != NodeKey::ZERO)
    {
        strName += " {";
        strName += QString::number(key.GetKey());
        strName += "}";
    }
#endif

    setText(0, strName);
    setCheckState(0, Qt::Checked);
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::TreeObjectItem(SceneSegment* pObject, QTreeWidgetItem* parent)
    : QTreeWidgetItem(parent, QStringList())
    , m_pObject(pObject)
{
    QString strName(pObject->GetObjectName().c_str());
    strName += " ID - ";
    strName += QString::number(pObject->GetUniqueKey().GetKey());

#if TEST_MATH_SIMPLENAME
    NodeKey key = pObject->GetCustomKey();
    if (key != NodeKey::ZERO)
    {
        strName += " {";
        strName += QString::number(key.GetKey());
        strName += "}";
    }
#endif

    setText(0, strName);
    setCheckState(0, Qt::Checked);
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem::TreeObjectItem(const TreeObjectItem& other)
    : QTreeWidgetItem(other)
    , m_pObject(other.m_pObject)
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
SceneSegment* TreeObjectItem::object() const
{
    return m_pObject;
}

//-----------------------------------------------------------------------------
//
// ---
TreeObjectItem& TreeObjectItem::operator = (const TreeObjectItem& other)
{
    if (this != &other)
    {
        QTreeWidgetItem::operator = (other);
        m_pObject = other.m_pObject;
    }
    return *this;
}

/* GraphTreeView */
GraphTreeView::GraphTreeView(Selection* pWidget, QWidget* parent)
    : QTreeWidget(parent)
    , m_pWidget(pWidget)
{
    setFrameShape(QFrame::NoFrame);
    setHeaderHidden(true);
    setRootIsDecorated(false);
    setUniformRowHeights(false);
    setSelectionMode(QAbstractItemView::SingleSelection);

    setAutoFillBackground(false);
    connect(this, SIGNAL(itemSelectionChanged()), this, SLOT(slotTreeSelectionChanged()), Qt::DirectConnection);
}

//---------------------------------------------------------------------------
//
// ---
GraphTreeView::~GraphTreeView()
{
}

//---------------------------------------------------------------------------
//
// ---
TreeObjectItem* GraphTreeView::findItemByObject(const SceneSegment* object) const
{
    if (object == nullptr)
        return nullptr;
    TreeObjectItem* item = m_hashItems.value((SceneSegment*)object);
    return item != nullptr ? item : (!m_hashItems.isEmpty() ? m_hashItems.first() : nullptr);
}

//---------------------------------------------------------------------------
//
// ---
void GraphTreeView::slotTreeSelectionChanged()
{
    std::vector<uint> vObject;
    QList<QTreeWidgetItem*> selectedObjects = selectedItems();
    for (int i = 0, count = selectedObjects.count(); count > i; i++)
    {
        if (TreeObjectItem* pItem = dynamic_cast<TreeObjectItem*>(selectedObjects.at(i)))
            vObject.push_back(pItem->object()->GetUniqueKey().GetKey());
    }
    emit signalTreeSelectionChanged(vObject);
}

//---------------------------------------------------------------------------
//
// ---
void GraphTreeView::slotAppendItem(SceneSegment* pObject, SceneSegment* pParent)
{
    static bool bHasFirst = false;

    QString strName(pObject->GetObjectName().c_str());
//    if (strName == "Instance" || strName == "Assembly")
//        return;

    if (pParent == NULL)
    {
        TreeObjectItem* pItem = new TreeObjectItem(pObject);
        pItem->setIcon(0, QIcon(":res/filterseg24x24.png"));
        m_hashItems.insert(pObject, pItem);
        addTopLevelItem(pItem);
        pItem->setExpanded(true);
    }
    else if (TreeObjectItem* pFindParent = findItemByObject(pParent))
    {
        TreeObjectItem* pItem = new TreeObjectItem(pObject);
        pItem->setIcon(0, QIcon(":res/filterbody24x24.png"));

        m_hashItems.insert(pObject, pItem);

        pFindParent->addChild(pItem);
        if (!bHasFirst)
            pItem->setExpanded(true);
    }

    if (!bHasFirst && pParent)
        bHasFirst = true;

    if (this->parentWidget())
        QApplication::postEvent(this->parentWidget(), new QEvent(QEvent::LayoutRequest));
}

//---------------------------------------------------------------------------
//
// ---
void GraphTreeView::slotChangedNameObject(const SceneSegment* object)
{
    if (TreeObjectItem* pItem = findItemByObject(object))
        pItem->setText(0, object->GetObjectName().c_str());
}
