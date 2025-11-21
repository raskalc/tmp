#include "selection.h"

#include <QPainter>

#include <solid.h>
#include <cur_contour3d.h>
#include <vsn_geometryrep.h>
#include <vsn_pointgeometry.h>
#include <cur_line_segment3d.h>
#include <cur_line_segment.h>
#include <cur_contour.h>
#include <last.h>

static const int tree_margins = 4;    // height of the separator

#define LINE_SEGMENT 0
#if LINE_SEGMENT
static SceneSegment* CreateLineSegment(SceneSegment* pTopSegment)
{
    Q_ASSERT(pTopSegment != nullptr);
    MbContour* pSketch = new MbContour();
    pSketch->AddSegment(new MbLineSegment(MbCartPoint(0.0, 0.0), MbCartPoint(0.0, 50.0)));
    pSketch->AddSegment(new MbLineSegment(MbCartPoint(0.0, 50.0), MbCartPoint(50.0, 50.0)));
    pSketch->AddSegment(new MbLineSegment(MbCartPoint(50.0, 50.0), MbCartPoint(50.0, 0.0)));

    MbPlacement3D pl;
    MbPlaneInstance* pPlaneInstance = new MbPlaneInstance(*pSketch, pl);
    MathRepresentation* pRepresentation = new MathRepresentation();
    pRepresentation->SetMathItem(pPlaneInstance);
    SceneSegment* pSceneSegment = new SceneSegment(pRepresentation, pTopSegment);

    pl.SetOrigin(MbCartPoint3D(0.0, 100.0, 0.0));
    pSceneSegment->CreateRelativeMatrix(MbMatrix3D(pl));
    return pSceneSegment;
}
#endif

#define FIND_TOPOLOGYBYHASH 0
#if FIND_TOPOLOGYBYHASH
static MbTopologyItem* findTopologyByHash(const MbSolid* solid, uint32 primitiveId, ObjectType typeObject)
{
    RPArray<MbTopologyItem> items;
    switch (typeObject)
    {
        case ObjectType::Face: 
        {
            solid->GetFaces(items);
            break;
        }
        case ObjectType::Edge:
        {
            RPArray<MbCurveEdge> edges;
            solid->GetEdges(edges);
            std::copy(edges.begin(), edges.end(), std::back_inserter(items));
            break;
        }
        case ObjectType::Vertex:
        {
            RPArray<MbVertex> vertexes;
            solid->GetVertices(vertexes);
            std::copy(vertexes.begin(), vertexes.end(), std::back_inserter(items));
            break;
        }
    }
    for (MbTopologyItem* curItem : items)
    {
        if (curItem->GetName().Hash() == primitiveId)
            return curItem;
    }
    return nullptr;
}
#endif

static QString typePrimitive(InstSelectionItem* item)
{
    QString strText("N");
    switch (item->GetType())
    {
        case ObjectType::Vertex: strText = QString("Vertex"); break;
        case ObjectType::Edge: strText = QString("Edge"); break;
        case ObjectType::Face: strText = QString("Face"); break;
    }
    return strText;
}

/* _selectSegment */
static void _selectSegment(SelectionManagerPtr ptrSelectManager, SceneSegment* pSegment)
{
    if (pSegment->GetRepresentation() == nullptr)
    {
        auto listItem = pSegment->GetChildSegments();
        for (auto it = listItem.begin(); it != listItem.end(); ++it)
        {
            SceneSegment* pSegmentItem = (*it);
            if (pSegmentItem->GetRepresentation() == nullptr)
                _selectSegment(ptrSelectManager, pSegmentItem);
            else
                ptrSelectManager->Select(pSegmentItem->GetUniqueKey());
        }
    }
}

/*ColorButton*/
ColorButton::ColorButton(QWidget* parent) 
    : QPushButton(parent) 
{
    setAutoFillBackground(true);
    QFontMetrics fm(font());
    QRect rc = fm.boundingRect("XXXXXX");
    QSize sz(150, rc.height() + 4);
    setIconSize(sz);
    QObject::connect(this, SIGNAL(released()), this, SLOT(chooseColor()));
}

void ColorButton::chooseColor()
{
    QColor newCol = QColorDialog::getColor(m_color, this);
    if (newCol.isValid())
        setColor(newCol);
}

void ColorButton::setColor(const QColor& clr)
{
    if (m_color != clr)
    {
        m_color = clr;
        QFontMetrics fm(font());
        QRect rc = fm.boundingRect(text());

        QSize sz = iconSize();
        QPixmap px(sz);
        QPainter p(&px);
        p.fillRect(QRect(QPoint(0, 0), sz), m_color);
        QIcon icon; icon.addPixmap(px);
        setIcon(icon);
        emit colorChanged(m_color);
    }
}


/* Selection */
Selection::Selection()
    : m_pModel(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_pTreeWidget(nullptr)
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
    , m_pFindArea(nullptr)
    , m_pGroupFilter(nullptr)
    , m_curPoint(QtVision::findCursor(this))
    , m_curEdge(QCursor(QPixmap(":/res/edge.cur")))
    , m_curFace(QCursor(QPixmap(":/res/face.cur")))
    , m_curVertex(QCursor(QPixmap(":/res/vertex.cur")))
{
}

//---------------------------------------------------------------------------
//
// ---
Selection::~Selection()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
}

//---------------------------------------------------------------------------
//
// ---
bool Selection::isValid() const
{
    return m_pModel != nullptr;
}

//---------------------------------------------------------------------------
//
// ---
QColor Selection::highlightColor() const
{
    Color clr = m_ptrSelectManager->GetHighlightColor();
    return QColor(clr.GetRed(), clr.GetGreen(), clr.GetBlue());
}

//---------------------------------------------------------------------------
//
// ---
QColor Selection::selectionColor() const
{
    Color clr = m_ptrSelectManager->GetSelectionColor();
    return QColor(clr.GetRed(), clr.GetGreen(), clr.GetBlue());
}

//-----------------------------------------------------------------------------
//
// ---
GraphTreeView* Selection::createGeometryList(QWidget* pParent)
{
    m_pTreeWidget = new GraphTreeView(this, pParent);
    QObject::connect(m_pTreeWidget, &QTreeWidget::currentItemChanged, this, &Selection::currentItemChanged);
    QObject::connect(m_pTreeWidget, &QTreeWidget::itemChanged, this, &Selection::itemChanged);
    Object::Connect(m_pSceneGenerator, &SceneGenerator::CreateSegment, m_pTreeWidget, &GraphTreeView::slotAppendItem);
    return m_pTreeWidget;
}

//---------------------------------------------------------------------------
//
// ---
void Selection::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(Point3DF(-0.10f, 0.0f, 500.0f));

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-10.0, -1.0, -10.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));

    graphicsView()->SetSmoothTransition(true);
    graphicsView()->SetOrientationUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);

    m_ptrSelectManager->SetSceneContent(sceneContent());
//    m_ptrSelectManager->SetFlagInverseSelectionMode(true);
    m_ptrSelectManager->SetObjectPickSelection(objectPickSelection());
    m_ptrSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    m_ptrSelectManager->SetDynamicHighlighting(true);
    m_pFindArea = new PrFindSelectArea(graphicsScene());
    m_pFindArea->SetMouseButtonsActivate(
        {VSN::mb_LButton ,
        (VSN::mb_LButton | VSN::mb_Control), // Multi (-oldObject +newObject)
        (VSN::mb_LButton | VSN::mb_Shift)}); // Multi (+oldObject)
    objectPickSelection()->AddFindProcess(m_pFindArea);

#if OTHER_METHOD_1 
#if OTHER_METHOD_2 
    m_pFindArea->SetEnabled(false);
#endif
    m_ptrSelectManager->SetMouseActivateSelection(SelectionManager::Pressed);
    Object::Connect(m_pFindArea, &PrFindSelectArea::signalStartArea, this, &Selection::slotStartArea);
#if OTHER_METHOD_2 
    Object::Connect(m_pFindArea, &PrFindSelectArea::signalFinishArea, this, &Selection::slotFinishArea);
#endif
#endif
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Selection::slotItemSelectModified);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalItemsSelectModified, this, &Selection::slotItemSelectModified);
    updateActionCheckFilter();
    loadFile();
}

//---------------------------------------------------------------------------
//
// ---
void Selection::loadFile()
{
    QFile file(":/res/selection.c3d");
    if (!file.open(QFile::ReadOnly))
        return;
    QByteArray byteData = file.readAll();
    m_pModel = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length());
    if (m_pModel != nullptr)
    {
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        QtVision::createProcessesCameraControls(graphicsEngine());
#if LINE_SEGMENT
        CreateLineSegment(pTopSegment);
#endif
        ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &Selection::slotFinishBuildRep);
        m_pSceneGenerator->CreateSceneSegment(m_pModel, pTopSegment);
        m_pSceneGenerator->StartBuildGeometry(/*CommandType::Synchronous*/);
    }
}

//---------------------------------------------------------------------------
//
// ---
void Selection::updateActionCheckFilter()
{
    Filter filer = m_ptrSelectManager->GetFilterObject();
    auto lstActions = m_pGroupFilter->actions();
    for (auto it = lstActions.begin(); it != lstActions.end(); ++it)
    {
        QAction* action = (*it);
        if (action->objectName() == QString("ID_:/res/filter24x24.png"))
            action->setChecked(filer.CheckFlag(SubPrim));
//        else if (action->objectName() == QString("ID_:/res/filterseg24x24.png"))
//            action->setChecked(filer.checkFlag(SubSegment));
        else if (action->objectName() == QString("ID_:/res/filterbody24x24.png"))
            action->setChecked(filer.CheckFlag(SubBody));
        else if (action->objectName() == QString("ID_:/res/filterface24x24.png"))
            action->setChecked(filer.CheckFlag(SubFace));
        else if (action->objectName() == QString("ID_:/res/filteredge24x24.png"))
            action->setChecked(filer.CheckFlag(SubEdge));
        else if (action->objectName() == QString("ID_:/res/filtervertex24x24.png"))
            action->setChecked(filer.CheckFlag(SubVertex));
    }
}


//---------------------------------------------------------------------------
//
// ---
void Selection::slotFinishBuildRep()
{
    m_ptrSelectManager->UnselectAll();
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotStartArea(bool& bAllow)
{
#if OTHER_METHOD_1
    bAllow = !m_pFindArea->IsObjectUnderCursor();
#else
    VSN_UNUSED(bAllow);
#endif
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotFinishArea()
{
#if OTHER_METHOD_2
    m_pFindArea->SetEnabled(false);
#endif
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotSelectByRectTriggered()
{
#if OTHER_METHOD_2
    m_pFindArea->SetEnabled(true);
#endif
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotFilterTriggered(QAction* action)
{
    Filter filer = m_ptrSelectManager->GetFilterObject();
    if (action->objectName() == QString("ID_:/res/filter24x24.png"))
    {
        if (action->isChecked())
            filer = SubPrim;
    }
    else if (action->objectName() == QString("ID_:/res/filterseg24x24.png"))
    {
    }
    else if (action->objectName() == QString("ID_:/res/filterbody24x24.png"))
        m_ptrSelectManager->SetBodySelectionEnabled(action->isChecked());
    else if (action->objectName() == QString("ID_:/res/filterface24x24.png"))
        m_ptrSelectManager->SetFaceSelectionEnabled(action->isChecked());
    else if (action->objectName() == QString("ID_:/res/filteredge24x24.png"))
        m_ptrSelectManager->SetEdgeSelectionEnabled(action->isChecked());
    else if (action->objectName() == QString("ID_:/res/filtervertex24x24.png"))
        m_ptrSelectManager->SetVertexSelectionEnabled(action->isChecked());
    updateActionCheckFilter();
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotHighlightColor(const QColor& clr)
{
    m_ptrSelectManager->SetHighlightColor(Color(clr.red(), clr.green(), clr.blue()));
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotSelectionColor(const QColor& clr)
{
    m_ptrSelectManager->SetSelectionColor(Color(clr.red(), clr.green(), clr.blue()));
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotDynamicHighlighting(int state)
{
    m_ptrSelectManager->SetDynamicHighlighting(state == Qt::Checked);
    update();
}

//---------------------------------------------------------------------------
//
// ---
void Selection::slotItemSelectModified()
{
    QFontMetrics fm(m_pVisionTable->font());
    const int height = fm.boundingRect("X").height() + fm.boundingRect("X").height() / 2;

    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    if (lstItem.size() == 0)
    {
        bool bBlocked = m_pTreeWidget->blockSignals(true);
        auto list = m_pTreeWidget->selectedItems();
        for (auto it = list.begin(); it != list.end(); ++it)
        {
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
            m_pTreeWidget->setItemSelected(*it, false);
#else
            (*it)->setSelected(false);
#endif
        }
        m_pTreeWidget->blockSignals(bBlocked);
    }
    m_pVisionTable->clearContents();
    m_pMathTable->clearContents();
    m_pVisionTable->setRowCount(static_cast<int>(lstItem.size()));
    m_pMathTable->setRowCount(static_cast<int>(lstItem.size()));
    int index = 0;
    for (auto it : lstItem)
    {
        if (InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(it))
        {
#if FIND_TOPOLOGYBYHASH
            MbPath path = item->GetMathPath();
            const MbItem* pMathItem = m_pModel->GetItemByPath(path, MbMatrix3D());
            if (pMathItem != nullptr)
            {
                const MbSolid* pSolid = static_cast<const MbSolid*>(pMathItem);
                uint32 id = item->GetMathPrimitive();
                if (id != c3d::UNDEFINED_SNAME)
                {
                    MbTopologyItem* pTopologyItem = findTopologyByHash(pSolid, item->GetMathPrimitive(), item->GetType());
                    pTopologyItem = pTopologyItem;
                    Q_ASSERT(pTopologyItem != nullptr);
                }
            }
#endif
#if 0
            if (const SceneSegment* pSegment = item->GetSceneSegment())
            {
                if (MathRepresentation* pRep = vobject_cast<MathRepresentation*>(pSegment->GetRepresentation()))
                {
                    if (MeshGeometry* pGeometry = vobject_cast<MeshGeometry*>(pRep->GetGeomAt(0)))
                    {
                        uint id = item->GetPrimitiveId();
                        pGeometry->SetVisibleTriangles(id, false);
                        bool isVisible = pGeometry->IsVisibleTriangles(id);
                        isVisible = isVisible;
                    }
                }
            }
#endif
            bool bBlocked = m_pVisionTable->blockSignals(true);
            String strKey = item->GetNodeKey().ToString();
            m_pVisionTable->setItem(index, 0, new QTableWidgetItem(strKey.c_str()));
            m_pVisionTable->setItem(index, 1, new QTableWidgetItem(QString::number(item->GetIndexBody())));
            m_pVisionTable->setItem(index, 2, new QTableWidgetItem(QString::number(item->GetPrimitiveId())));
            m_pVisionTable->setVerticalHeaderItem(index, new QTableWidgetItem(typePrimitive(item)));
            m_pVisionTable->setRowHeight(index, height);

            MbPath path = item->GetMathPath();
            if (path.Count() > 0)
            {
                m_pMathTable->setItem(index, 0, new QTableWidgetItem(QString::number(item->GetMathPath().Hash())));
                m_pMathTable->setItem(index, 1, new QTableWidgetItem(QString::number(item->GetMathPrimitive())));
                m_pMathTable->setVerticalHeaderItem(index, new QTableWidgetItem(typePrimitive(item)));
                m_pMathTable->setRowHeight(index, height);
            }
            m_pVisionTable->blockSignals(bBlocked);
            index++;
        }
    }
}

//-----------------------------------------------------------------------------
//
// ---
void Selection::currentItemChanged(QTreeWidgetItem* current, QTreeWidgetItem* previous)
{
    Q_UNUSED(previous);
    m_ptrSelectManager->UnselectAll();
    if (TreeObjectItem* pWidgetItem = dynamic_cast<TreeObjectItem*>(current))
    {
        if (SceneSegment* pCurrentSegment = pWidgetItem->object())
        {
            if (pCurrentSegment->GetRepresentation() == nullptr)
                _selectSegment(m_ptrSelectManager, pCurrentSegment);
            else
                m_ptrSelectManager->Select(pCurrentSegment->GetUniqueKey());
        }
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void Selection::itemChanged(QTreeWidgetItem* item)
{
    if (TreeObjectItem* pWidgetItem = dynamic_cast<TreeObjectItem*>(item))
    {
        SceneSegment* pCurrentSegment = pWidgetItem->object();
        pCurrentSegment->SetVisible(item->checkState(0) == Qt::Checked);
        update();
    }
}

//---------------------------------------------------------------------------
//
// ---
void Selection::mouseMoveEvent(QMouseEvent* event)
{
    QtVision::QtOpenGLSceneWidget::mouseMoveEvent(event);

    ObjectType type = ObjectType::None;
    if (SelectionItem* item = m_ptrSelectManager->GetHighlightItem())
        type = item->GetType();

    QCursor curCursor;
    switch (type)
    {
        case ObjectType::Vertex: curCursor = m_curVertex; break;
        case ObjectType::Edge:   curCursor = m_curEdge;   break;
        case ObjectType::Face:   curCursor = m_curFace;   break;
        default: curCursor = m_curPoint; break;
    }
    setCursor(curCursor);
}
