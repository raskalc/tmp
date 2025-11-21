#include "groupgeometry.h"
#include <QFileDialog>
#include <QToolButton>
#include <QMessageBox>
#include <QColorDialog>

#include <mesh.h>
#include <attr_product.h>
#include <instance.h>
#include <mesh.h>
#include <assembly.h>
#include <attr_color.h>
#include <conv_predefined.h>
#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>

#include <vsn_specialwidgets.h>
#include <qt_aboutscenewidget.h>
#include <qlogging.h>
#include <last.h>

static double factor = 0.01;

// ---
static WString GetNameMathItem(const MbItem* pItem)
{
    WString name;
    std::vector< MbAttribute* > attrib;
    pItem->GetAttributes(attrib, at_ProductAttribute, at_ProductInfo);

    if (!attrib.empty())
    {
        MbProductInfo* prod = static_cast<MbProductInfo *>(attrib[0]);
        c3d::string_t sId, sName, sDescr;
        prod->GetData(sId, sName, sDescr);
        if (!sName.empty())
            name = String(sName.c_str());
    }
    return name;
}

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

//-----------------------------------------------------------------------------
// 
// ---
GroupGeometry::GroupGeometry(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_zoomToFit(true)
    , m_pModel(nullptr)
    , m_pSaveItem(nullptr)
    , m_pSegModel(nullptr)
    , m_pProcessCamera(nullptr)
    , m_pProcessRotation(nullptr)
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
    , m_pListWidget(nullptr)
{
    setFocusPolicy(Qt::StrongFocus);
//    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom;
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom;// | QtVision::pt_Rotate;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);

    m_pProcessRotation = new PrCameraComplexRotation(graphicsScene(), graphicsEngine()->GetTopEssence());
    GravityPointWidget* pGravityPoint = m_pProcessRotation->GetGravityPoint();
    pGravityPoint->SetStyle(GravityPointWidget::Style::Torus);
    m_pProcessRotation->SetMouseButtonsActivate({ VSN::mb_RButton });
    m_pProcessRotation->SetAlignedToScreenCenter(false);
}

GroupGeometry::~GroupGeometry()
{
    if (m_pSaveItem != nullptr)
        ::ReleaseItem(m_pSaveItem);

    ::ReleaseItem(m_pModel);
    VSN_DELETE_AND_NULL(m_pProcessCamera);
}

//-----------------------------------------------------------------------------
// 
// ---
void GroupGeometry::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0, -1.0, -1.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);

    // Render Statistics
    setAboutSceneWidget(new QtVision::QtAboutSceneWidget(this));
    RenderStatistics::SetActivation(true);

    GlobalFlags::SetPixelCullingEnabled(true);

    GlobalFlags::SetFaceCulling(CullFaces::Back);
    viewport()->GetCamera()->SetUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetDefaultUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->SetPixelCullingSize(35);
    mainLight()->SetDoubleSided(false);

    // надо написать manager для процессов
    ObjectPickSelection* pPickSelection = objectPickSelection();
    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(pPickSelection);
    m_ptrSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    m_ptrSelectManager->SetDynamicHighlighting(true);
//    m_ptrSelectManager->SetSelectionMatchesTransparency(true);
//    m_ptrSelectManager->GetObjectPickSelection()->SetHoverEnabled(false);

    m_ptrSelectManager->SetBodySelectionEnabled(true);
//    m_ptrSelectManager->SetFaceSelectionEnabled(true);
//    m_ptrSelectManager->SetEdgeSelectionEnabled(true);
//    m_ptrSelectManager->SetVertexSelectionEnabled(true);

    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalCurrentItemsModified, this, &GroupGeometry::slotCurrentItemsModified);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &GroupGeometry::slotItemSelectModified);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);

    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    if (pMarker) pMarker->SetEnabled(true);

    PrFindSelectArea* m_pFindArea = new PrFindSelectArea(graphicsScene());
    m_pFindArea->SetMouseButtonsActivate({VSN::mb_LButton,
        (VSN::mb_LButton | VSN::mb_Control), // Multi (-oldObject +newObject)
        (VSN::mb_LButton | VSN::mb_Shift)}); // Multi (+oldObject)
    Object::Connect(m_pFindArea, &PrFindSelectArea::signalToResetPreselectedObjects, m_ptrSelectManager.get(),
        &SelectionManager::slotUnselectAll);
    objectPickSelection()->AddFindProcess(m_pFindArea);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::openModel()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    const QString lastUserPath;
    QStringList filters = QtVision::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    const QStringList files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters);
#else 
    const QStringList files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (files.count() > 0)
    {
        if (files.size() == 1)
            setWindowTitle(QObject::tr("Group Geometry") + " - " + files[0] );
        else
            setWindowTitle(QObject::tr("Group Geometry"));

        RenderStatistics::ResetLoadedBodies();
        if (files.count() > 1)
            emit setVisibleProgress(true);
        if (m_pSegModel != nullptr)
        {
            sceneContent()->Clear();
            m_pSegModel = nullptr;
            m_pListWidget->clear();
        }

        if (m_pModel != nullptr)
            ::ReleaseItem(m_pModel);
    }
    else
        return;

    if (m_pModel != nullptr)
        Q_ASSERT(false);

    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    m_pModel = new MbModel();
    loadMergeAllFiles(files);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::saveModel()
{
    if (m_pModel == nullptr)
        return;
    const QString lastUserPath;
    QStringList filters = QtVision::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Model"), lastUserPath, oneLineFilters);
#else 
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Model"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 

    if (!fileName.isEmpty())
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        MbeConvResType readRes = cnv_Success;
        ConvConvertorProperty3D convProperties;
        convProperties.enableAutostitch = false;//::GetAutostitchData( convProperties.autostitchPrecision );
        convProperties.fileName.assign(c3d::WToPathstring(fileName.toStdWString()));
        readRes = c3d::ExportIntoFile(*m_pModel, c3d::WToPathstring(fileName.toStdWString()), &convProperties);
        if (readRes != cnv_Success)
            vsnWarning("Model write error");
        QApplication::restoreOverrideCursor();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::buildSceneFromModel(const MbItem* pItem, const MbMatrix3D& mx, 
    MbPath& path, const WString& text)
{
    if (pItem == nullptr)
        return;

    if (pItem->IsA() == st_Solid || pItem->IsA() == st_Mesh || pItem->IsA() == st_WireFrame)
    {
        MathGroupRepresentation* pGroupRepresentation = groupRepresentation();
        double mathSag = Math::visualSag;
        if (pItem->IsA() != st_Mesh)
        {
            MbCube cube; pItem->AddYourGabaritTo(cube);
            double maxSize = std::max(cube.GetLengthX(), cube.GetLengthY());
            maxSize = std::max(maxSize, cube.GetLengthZ());
            double calcSag = mathSag * (maxSize * factor);
            if (calcSag > mathSag)
                mathSag = calcSag;
        }
        const MbItem* pCurrentItem = pItem;
        size_t index = m_lstItem.indexOf(pItem);
        if (index != -1)
            pCurrentItem = m_lstItem.at(index);

        MathGroupItem* pGroupItem = pGroupRepresentation->AddItem(pCurrentItem, mx, mathSag, false);
        if (index == -1)
            m_lstItem << pItem;

        path.Add(pItem->GetItemName());
        pGroupItem->SetPath(path);
        path.clear();

        WString name = text;
        if (name.IsEmpty())
            name = GetNameMathItem(pItem);
        pGroupItem->SetText(name);
    }
    else if (pItem->IsA() == st_Instance)
    {
        path.Add(pItem->GetItemName());
        const MbInstance* pInstance = (const MbInstance*)pItem;
        MbMatrix3D matrix = pInstance->GetPlacement().GetMatrixFrom();
        buildSceneFromModel(pInstance->GetItem(), matrix * mx, path, GetNameMathItem(pItem));
    }
    else if (pItem->IsA() == st_Assembly)
    {
        path.Add(pItem->GetItemName());
        const MbAssembly* pAssembly = (const MbAssembly*)pItem;
        for (size_t i = 0, iCount = pAssembly->ItemsCount(); i < iCount; i++)
            buildSceneFromModel(pAssembly->GetItem(i), mx, path, text);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::loadSceneFromModel(const MbModel* pModel)
{
    VSN_ASSERT(pModel != nullptr);
    MbPath path;
    String name;
    MbMatrix3D mx;
    MbModel::ItemConstIterator drawIter(pModel->CBegin());
    MbModel::ItemConstIterator drawEnd(pModel->CEnd());
    for (; drawIter != drawEnd; ++drawIter)
        buildSceneFromModel(*drawIter, mx, path, name);
    groupRepresentation()->RebuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::loadMergeAllFiles(const QStringList& files)
{
    bool isbProgress = files.count() > 1;
    if (isbProgress)
        emit setProgressRange(0, files.count());

    for (int i = 0; i < files.count(); ++i)
    {
        QString fileName = files.at(i);
        if (fileName.isEmpty())
            continue;

        MbModel* pModel = new MbModel;
        ::AddRefItem(pModel);

        ConvConvertorProperty3D convProperties;
        convProperties.enableAutostitch = true;
        convProperties.autostitchPrecision = Math::visualSag;
        convProperties.fileName = c3d::WToPathstring(fileName.toStdWString());
        if (c3d::ImportFromFile(*pModel, c3d::WToPathstring(fileName.toStdWString()), &convProperties, nullptr) == cnv_Success)
            m_pModel->AddModel(*pModel);
        ::ReleaseItem(pModel);

        if (isbProgress)
            emit buildProgress(i);
    }

    if (isbProgress)
    {
        emit resetProgress();
        emit setVisibleProgress(false);
    }

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    MathGroupRepresentation* pGroupRep = new MathGroupRepresentation();
//    pGroupRep->SetBuildType(CommandType::Synchronous);
//    pGroupRep->SetBuildWireframe(true);
//    pGroupRep->SetPen(Pen(Color(0, 0, 255), 4.0f));
    Object::Connect(pGroupRep, &MathGroupRepresentation::OnBuildCompleted, this, &GroupGeometry::slotFinishBuildRep);
    m_pSegModel = new SceneSegment(pGroupRep, pTopSegment);

    loadSceneFromModel(m_pModel);
    ::AddRefItem(m_pModel);
}

//-----------------------------------------------------------------------------
//
// ---
float GroupGeometry::GetSmoothTransitionDuration() const
{
    return graphicsView()->GetSmoothTransitionDuration();
}

//-----------------------------------------------------------------------------
//
// ---
QListWidget* GroupGeometry::createGeometryList(QWidget* parent)
{
    m_pListWidget = new QListWidget(parent);
    QObject::connect(m_pListWidget, &QListWidget::currentItemChanged, this, &GroupGeometry::currentItemChanged);
    QObject::connect(m_pListWidget, &QListWidget::itemChanged, this, &GroupGeometry::itemChanged);
    return m_pListWidget;
}

MathGroupRepresentation* GroupGeometry::groupRepresentation() const
{
    MathGroupRepresentation* pGroupRepresentation = vobject_cast<MathGroupRepresentation*>(m_pSegModel->GetRepresentation());
    return pGroupRepresentation;
}

//-----------------------------------------------------------------------------
// 
// ---
int GroupGeometry::findItemTree(MathGroupItem* pItem) const
{
    Q_ASSERT(pItem != nullptr);
    for (int row = 0, count = m_pListWidget->count(); count > row; ++row)
    {
        if (ListGroupGeometryItem* pTreeItem = dynamic_cast<ListGroupGeometryItem*>(m_pListWidget->item(row)))
        {
            if (pItem == pTreeItem->dataItem())
                return row;
        }
    }
    return -1;
}

//-----------------------------------------------------------------------------
//
// ---
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
void GroupGeometry::enterEvent(QEvent* event)
#else
void GroupGeometry::enterEvent(QEnterEvent* event)
#endif
{
    QtVision::QtOpenGLSceneWidget::enterEvent(event);
    setFocus();
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::currentItemChanged(QListWidgetItem* current, QListWidgetItem* previous)
{
    Q_UNUSED(previous);
    if (m_pSegModel == nullptr)
        return;
    m_ptrSelectManager->UnselectAll();
    if (ListGroupGeometryItem* pWidgetItem = dynamic_cast<ListGroupGeometryItem*>(current))
    {
        MathGroupItem* pGroupItem = pWidgetItem->dataItem();
        Q_ASSERT(pGroupItem != nullptr);
        if (pGroupItem->IsHidden())
            return;
        m_ptrSelectManager->Select(m_pSegModel->GetUniqueKey(), pGroupItem->GetUniqueKey());
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void GroupGeometry::itemChanged(QListWidgetItem* item)
{
    if (ListGroupGeometryItem* pWidgetItem = dynamic_cast<ListGroupGeometryItem*>(item))
    {
        MathGroupItem* pGroupItem = pWidgetItem->dataItem();
        Q_ASSERT(pGroupItem != nullptr);
        if (SelectionItem* selItem = m_ptrSelectManager->GetSelection(m_pSegModel->GetUniqueKey(), pGroupItem->GetUniqueKey()))
        {
            if (InstSelectionItem* instSelItem = dynamic_cast<InstSelectionItem*>(selItem))
                m_ptrSelectManager->Unselect(instSelItem->GetNodeKey(), instSelItem->GetItemKey(), instSelItem->GetIndexBody(), instSelItem->GetPrimitiveId());
        }
        pGroupItem->SetHidden(item->checkState() == Qt::Unchecked);
        update();
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void GroupGeometry::fillGeometryList()
{
    m_pListWidget->setCurrentItem(nullptr);
    m_pListWidget->clear();

    MathGroupRepresentation* pGroupRepresentation = groupRepresentation();
    const auto& listItem = pGroupRepresentation->GetItems();
    int row = 0;
    for (auto it = listItem.begin(); it != listItem.end(); ++it)
    {
        MathGroupItem* mathGroupItem = (*it);
        ListGroupGeometryItem* pListGroupGeometryItem = new ListGroupGeometryItem(m_pSegModel, mathGroupItem);
        pListGroupGeometryItem->setCheckState(mathGroupItem->IsHidden() ? Qt::Unchecked : Qt::Checked);
        m_pListWidget->insertItem(row, pListGroupGeometryItem);
        ++row;
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void GroupGeometry::slotFinishBuildRep(Geometry* pGeometry)
{
    VSN_UNUSED(pGeometry);
    QApplication::restoreOverrideCursor();
    if (m_zoomToFit)
        viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    m_zoomToFit = true;
    fillGeometryList();
    m_lstItem.clear();
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::slotFinishProcessCamera()
{
    VSN_DELETE_AND_NULL(m_pProcessCamera);
    ObjectList<PrBasicFindSelect*> lst = m_ptrSelectManager->GetObjectPickSelection()->GetFindProcesses();
    for(int i = 0, count = lst.size(); count > i; ++i)
        lst.at(i)->SetEnabled(true);
    emit setZoomBoxChecked(vobject_cast<PrCameraZoomBox*>(m_pProcessCamera) != nullptr);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::setRenderingMode()
{
    if (QToolButton* pToolButton = qobject_cast<QToolButton*>(sender()))
    {
        if (pToolButton->objectName() == QLatin1String("Perspective"))
            viewport()->SetOrthographicProjection(!pToolButton->isChecked());
    }
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::runProcessZoomBox()
{
    m_ptrSelectManager->Unhighlight();
    m_ptrSelectManager->UnselectAll();
    m_pProcessCamera = new PrCameraZoomBox(graphicsView(), graphicsScene(), graphicsEngine()->GetTopEssence());
    Object::Connect(m_pProcessCamera, &PrCameraZoomBox::signalDeactivated, this, &GroupGeometry::slotFinishProcessCamera);

    auto lst = m_ptrSelectManager->GetObjectPickSelection()->GetFindProcesses();
    for (int i = 0, count = lst.size(); count > i; ++i)
        lst.at(i)->SetEnabled(false);
    emit setZoomBoxChecked(vobject_cast<PrCameraZoomBox*>(m_pProcessCamera) != nullptr);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::addBody()
{
    m_zoomToFit = false;
    double mathSag = Math::visualSag;
    groupRepresentation()->AddItem(m_pSaveItem, m_saveMatrix3D, mathSag);
    ::ReleaseItem(m_pSaveItem);
    m_pSaveItem = nullptr;
    emit setAddBodyEnabled(m_pSaveItem != nullptr);
    emit setDeleteBodyEnabled(m_ptrSelectManager->GetSelectionItems().size() > 0);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::deleteBody()
{
    MathGroupRepresentation* pGroupRep = groupRepresentation();
    m_zoomToFit = false;
    std::vector<NodeKey> itemKeys;
    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        InstSelectionItem* selItem = dynamic_cast<InstSelectionItem*>((*it));
        if (MathGroupItem* pGroupItem = pGroupRep->QueryGroupGeomByItem(selItem->GetItemKey()))
        {
            int row = findItemTree(pGroupItem);
            if (row != -1)
                delete (m_pListWidget->takeItem(row));

            itemKeys.push_back(pGroupItem->GetUniqueKey());
            m_ptrSelectManager->Unselect(m_pSegModel->GetUniqueKey(), pGroupItem->GetUniqueKey(), 0, 0);

            if (m_pSaveItem != nullptr)
                ::ReleaseItem(m_pSaveItem);

            m_pSaveItem = pGroupItem->GetItem();
            m_saveMatrix3D = pGroupItem->GetMatrix() ? MbMatrix3D(*pGroupItem->GetMatrix()) : MbMatrix3D();

            ::AddRefItem(m_pSaveItem);
        }
    }
    pGroupRep->DeleteItems(itemKeys);
    emit setAddBodyEnabled(m_pSaveItem != nullptr);
    emit setDeleteBodyEnabled(m_ptrSelectManager->GetSelectionItems().size() != 0);
    m_pListWidget->setCurrentItem(nullptr);
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::changeColor()
{
    QColor col = QColorDialog::getColor(QColor(), this);
    if (!col.isValid())
        return;

    MathGroupRepresentation* pGroupRep = groupRepresentation();
    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        InstSelectionItem* selItem = dynamic_cast<InstSelectionItem*>((*it));
        if (MeshGeometry* pGeometry = vobject_cast<MeshGeometry*>(selItem->GetGeometryItem()))
        {
#if 1
            Material* pMaterial = pGroupRep->GetSpecialMaterialItem(selItem->GetItemKey());
            if (pMaterial == nullptr)
                pMaterial = pGroupRep->CreateSpecialMaterial(selItem->GetItemKey());

            if (pMaterial != nullptr)
            {
                pMaterial->SetDiffuse(Color(col.red(), col.green(), col.blue()));
                //pMaterial->SetOpacity(0.46f);
            }
            else
#endif
            {
                /// Returns material of primitive by the specified identifier and LOD.
                if (Material* pMaterialPrim = pGeometry->GetMaterialPrimitiveById(selItem->GetPrimitiveId()))
                    pMaterialPrim->SetDiffuse(Color(col.red(), col.green(), col.blue()));
                else if (Material* pMaterialItem = pGroupRep->GetMaterialItem(selItem->GetItemKey()))
                    pMaterialItem->SetOpacity(0.2f);
            }
        }
    }
    m_ptrSelectManager->UnselectAll();
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::rotationTypeChanged(int index)
{
    if (index != -1)
        m_pProcessRotation->SetRotationType(static_cast<PrCameraComplexRotation::RotationType>(index));
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::slotSmoothTransitionChanged(bool state)
{
    graphicsView()->SetSmoothTransition(state);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::slotSmoothTransitionDurationChanged(double duration)
{
    graphicsView()->SetSmoothTransitionDuration(static_cast<float>(duration));
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::slotItemSelectModified()
{
#if FIND_TOPOLOGYBYHASH
    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        if (InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(*it))
        {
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
        }
    }
#endif
    emit setDeleteBodyEnabled(m_ptrSelectManager->GetSelectionItems().size() != 0);
}

//-----------------------------------------------------------------------------
//
// ---
void GroupGeometry::slotCurrentItemsModified(std::list<SelectionItem*>& oldItems, std::list<SelectionItem*>& newItems)
{
    oldItems = oldItems;
    newItems = newItems;
}

