#include <math_x.h>
#include <QtGui>
#include <QApplication>
#include <QGLContext>
#include <tool_enabler.h>
#include "lisencekey.h"
#include "qt_openglwidget.h"
#include "qt_openglcontext.h"
#include "qtgraphicsview.h"
#include <vsn_window.h>
#include "qtgraphicsscene.h"

#include <last.h>

//DEFINE_MAIN_FUNCTION(QtGraphicsView)

//-----------------------------------------------------------------------------
// 
// ---
QtGraphicsView::QtGraphicsView()
    : QGraphicsView()
{
    QtGraphicsScene* pGraphicsScene = new QtGraphicsScene(this);
    setScene(pGraphicsScene);

    QSurfaceFormat format;
    //format.setSwapBehavior(QSurfaceFormat::DoubleBuffer);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    format.setSwapInterval(0);

//    QtOpenGLWidget* pViewport = new QtOpenGLWidget();
//    pViewport->setFormat(format);
//    setViewport(pViewport);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

//-----------------------------------------------------------------------------
//
// ---
QtGraphicsView::~QtGraphicsView()
{
}

//-----------------------------------------------------------------------------
//
// ---
void QtGraphicsView::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent(event);
    QtGraphicsScene* pGraphicsScene = qobject_cast<QtGraphicsScene*>(scene());
    Q_ASSERT(pGraphicsScene != nullptr);
    pGraphicsScene->SetSizeViewport(event->size().width(), event->size().height());
    pGraphicsScene->setSceneRect(QRect(QPoint(0, 0), event->size()));
}

///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
class GrTreeObjectItem : public QTreeWidgetItem
{
public:
    GrTreeObjectItem(SceneSegment* object);
    GrTreeObjectItem(SceneSegment* object, QTreeWidgetItem *parent);
    GrTreeObjectItem(const GrTreeObjectItem& other);

    virtual ~GrTreeObjectItem();
    static bool m_bItemChanged;

public:
    SceneSegment* object() const;
    GrTreeObjectItem& operator = (const GrTreeObjectItem& other);
protected:
    SceneSegment* m_object;
};

bool GrTreeObjectItem::m_bItemChanged = false;
//-----------------------------------------------------------------------------
//
// ---
GrTreeObjectItem::GrTreeObjectItem(SceneSegment* object)
    : m_object(object)
{
    setCheckState(0, object->IsVisible() ? Qt::Checked : Qt::Unchecked);
    QString strName(object->GetObjectName().c_str()/*QString::fromWCharArray(object->GetObjectName().c_str())*/);
    strName += " ID -";
    strName += QString::number(object->GetUniqueKey().GetKey());
    setText(0, strName);
    setTextColor(0, QColor(255, 255, 255));
}

//-----------------------------------------------------------------------------
//
// ---
GrTreeObjectItem::GrTreeObjectItem(SceneSegment* object, QTreeWidgetItem* parent)
    : QTreeWidgetItem(parent, QStringList())
    , m_object(object)
{
    QString strName(object->GetObjectName().c_str()/*QString::fromWCharArray(object->GetObjectName().c_str())*/);
    strName += " ID -";
    strName += QString::number(object->GetUniqueKey().GetKey());
    setText(0, strName);
    setTextColor(0, QColor(255, 255, 255));
}

//-----------------------------------------------------------------------------
//
// ---
GrTreeObjectItem::GrTreeObjectItem(const GrTreeObjectItem& other)
    : QTreeWidgetItem(other)
    , m_object(other.m_object)
{
}

//-----------------------------------------------------------------------------
//
// ---
GrTreeObjectItem::~GrTreeObjectItem()
{
}

//-----------------------------------------------------------------------------
//
// ---
SceneSegment* GrTreeObjectItem::object() const
{
    return m_object;
}

//-----------------------------------------------------------------------------
//
// ---
GrTreeObjectItem& GrTreeObjectItem::operator = (const GrTreeObjectItem& other)
{
    if (this != &other)
    {
        QTreeWidgetItem::operator = (other);
        m_object = other.m_object;
    }
    return *this;
}

///////////////////////////////////////////////////////////////////////////////
//
//
///////////////////////////////////////////////////////////////////////////////
TreeSceneView::TreeSceneView(QWidget* parent)
    : QTreeWidget(parent)
{
    setFrameShape(QFrame::NoFrame);
    setHeaderHidden(true);
    viewport()->setAttribute(Qt::WA_NoSystemBackground, true);
    setRootIsDecorated(false);
    setUniformRowHeights(false);
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    connect(this, SIGNAL(itemSelectionChanged()), this, SLOT(slotTreeSelectionChanged()), Qt::DirectConnection);
    connect(this, SIGNAL(itemChanged(QTreeWidgetItem*, int)), this, SLOT(slotItemChanged(QTreeWidgetItem*, int)), Qt::DirectConnection);
}

//---------------------------------------------------------------------------
//
// ---
TreeSceneView::~TreeSceneView()
{
}

//---------------------------------------------------------------------------
//
// ---
GrTreeObjectItem* TreeSceneView::findItemByObject(const SceneSegment* object) const
{
    return m_hashItems.value((SceneSegment*)object);
}

//---------------------------------------------------------------------------
//
// ---
void TreeSceneView::slotTreeSelectionChanged()
{
    std::vector<uint> vObject;
    QList<QTreeWidgetItem*> selectedObjects = selectedItems();
    for (int i = 0, count = selectedObjects.count(); count > i; i++)
    {
        if (GrTreeObjectItem* pItem = dynamic_cast<GrTreeObjectItem*>(selectedObjects.at(i)))
            vObject.push_back(pItem->object()->GetUniqueKey().GetKey());
    }
    emit signalTreeSelectionChanged(vObject);
}

//---------------------------------------------------------------------------
//
// ---
void TreeSceneView::slotAppendItem(SceneSegment* pObject, SceneSegment* pParent)
{
    static bool bHasFirst = false;

    if (pParent == NULL)
    {
        GrTreeObjectItem* pItem = new GrTreeObjectItem(pObject);
        m_hashItems.insert(pObject, pItem);
        addTopLevelItem(pItem);
        pItem->setExpanded(true);
    }
    else if (GrTreeObjectItem* pFindParent = findItemByObject(pParent))
    {
        GrTreeObjectItem* pItem = new GrTreeObjectItem(pObject);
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
void TreeSceneView::slotChangedNameObject(const SceneSegment* object)
{
    if (GrTreeObjectItem* pItem = findItemByObject(object))
    {
        pItem->setText(0, object->GetObjectName().c_str()/*QString::fromWCharArray(object->GetObjectName().c_str())*/);
    }
}

//---------------------------------------------------------------------------
//
// ---
void TreeSceneView::slotItemChanged(QTreeWidgetItem* pItem, int column)
{
    if (GrTreeObjectItem* pObjectItem = dynamic_cast<GrTreeObjectItem*>(pItem))
    {
        GrTreeObjectItem::m_bItemChanged = true;
        setUpdatesEnabled(false);
        updateStateBranches(pItem, column);
        assessmentBranchParent(pItem, column);
        setUpdatesEnabled(true);
        GrTreeObjectItem::m_bItemChanged = false;
    }
}

//---------------------------------------------------------------------------
//
// ---
void TreeSceneView::updateStateBranches(QTreeWidgetItem* pItem, int column)
{
    if (GrTreeObjectItem* pObjectItem = dynamic_cast<GrTreeObjectItem*>(pItem))
    {
        std::list<SceneSegment*> listObject;

        SceneSegment* pObject = pObjectItem->object();
        Qt::CheckState state = pItem->checkState(column);

        if (pObject->IsVisible() && state == Qt::Unchecked)
        {
            pObject->SetVisible(false);
            listObject.push_back(pObject);
            // оценка состояния ветки
            assessmentBranchChild(pItem, column);
        }
        else if (!pObject->IsVisible() && state == Qt::Checked)
        {
            pObject->SetVisible(true);
            listObject.push_back(pObject);
            // оценка состояния ветки
            assessmentBranchChild(pItem, column);
        }
        else if (state == Qt::Checked || state == Qt::Unchecked)
        {
            // оценка состояния ветки
            assessmentBranchChild(pItem, column);
        }

        if (!listObject.empty())
            emit signalTreeShowHideChanged(listObject);
    }
}

//---------------------------------------------------------------------------
//
// ---
void TreeSceneView::assessmentBranchChild(QTreeWidgetItem* pItem, int column)
{
    if (GrTreeObjectItem* pObjectItem = dynamic_cast<GrTreeObjectItem*>(pItem))
    {
        Qt::CheckState state = Qt::Checked;
        if (pObjectItem->checkState(column) == Qt::Unchecked)
            state = Qt::Unchecked;

        for (int i = 0, count = pObjectItem->childCount(); count > i; i++)
        {
            QTreeWidgetItem* pChildItem = pObjectItem->child(i);
            if (pChildItem == NULL || pChildItem->checkState(column) == state)
                continue;

            blockSignals(true);
            GrTreeObjectItem item(*(GrTreeObjectItem*)pChildItem);
            item.setCheckState(column, state);
            *pChildItem = item;
            updateStateBranches(pChildItem, column);
            blockSignals(false);
        }
    }
}

//---------------------------------------------------------------------------
//
// ---
void TreeSceneView::assessmentBranchParent(QTreeWidgetItem* pItem, int column)
{
    if (GrTreeObjectItem* pObjectItem = dynamic_cast<GrTreeObjectItem*>(pItem))
    {
        if (QTreeWidgetItem* pParentItem = pObjectItem->parent())
        {
            QVector<Qt::CheckState> vecChecked;
            QVector<Qt::CheckState> vecUnchecked;
            QVector<Qt::CheckState> vecPartiallyChecked;

            int count = pParentItem->childCount();
            for (int i = 0; count > i; i++)
            {
                QTreeWidgetItem* pChildItem = pParentItem->child(i);
                if (pChildItem == NULL)
                    continue;

                Qt::CheckState state = pChildItem->checkState(column);
                if (state == Qt::Checked)
                    vecChecked << state;
                else if (state == Qt::Unchecked)
                    vecUnchecked << state;
                else if (state == Qt::PartiallyChecked)
                    vecPartiallyChecked << state;
            }

            blockSignals(true);
            if (vecChecked.size() == count)
                pParentItem->setCheckState(column, Qt::Checked);
            else if (vecUnchecked.size() == count)
                pParentItem->setCheckState(column, Qt::Unchecked);
            else if (vecChecked.size() > 0 && vecUnchecked.size() > 0)
                pParentItem->setCheckState(column, Qt::PartiallyChecked);
            else if (vecPartiallyChecked.size() > 0 && vecUnchecked.size() > 0)
                pParentItem->setCheckState(column, Qt::PartiallyChecked);
            else if (vecPartiallyChecked.size() > 0 && vecChecked.size() > 0)
                pParentItem->setCheckState(column, Qt::Checked);
            blockSignals(false);

            assessmentBranchParent(pParentItem, column);
        }
    }
}
