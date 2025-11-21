#include "postprocess.h"
#include <QFileDialog>
#include <QToolButton>
#include <QMessageBox>
#include <QColorDialog>
#include <QHeaderView>

#include <mesh.h>
#include <attr_product.h>
#include <instance.h>
#include <mesh.h>
#include <assembly.h>
#include <attr_color.h>
#include <conv_predefined.h>
#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>

#include <qt_aboutscenewidget.h>
#include <last.h>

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

//-----------------------------------------------------------------------------
// 
// ---
PostProcess::PostProcess(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_bUniteVerProcess(false)
    , m_ptrModel(nullptr)
    , m_pSegModel(nullptr)
    , m_pProcessCamera(nullptr)
    , m_pTableListWidget(nullptr)
{
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom | QtVision::pt_Rotate;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);
}

PostProcess::~PostProcess()
{
    VSN_DELETE_AND_NULL(m_pProcessCamera);
}

//-----------------------------------------------------------------------------
// 
// ---
void PostProcess::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0, -1.0, -1.0);
//    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);

    // Render Statistics
    setAboutSceneWidget(new QtVision::QtAboutSceneWidget(this));
    RenderStatistics::SetActivation(true);

    GlobalFlags::SetPixelCullingEnabled(true);
    GlobalFlags::SetFaceCulling(CullFaces::Back);

    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->GetCamera()->SetUpVector(Vector3DF::yAxis);
    viewport()->GetCamera()->SetDefaultUpVector(Vector3DF::yAxis);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->SetPixelCullingSize(35);
    graphicsView()->GetOrientationMarker()->SetEnabled(false);
    graphicsView()->SetSmoothTransition(true);
    graphicsView()->SetSmoothTransitionDuration(0.5f);
    mainLight()->SetDoubleSided(false);
}

//-----------------------------------------------------------------------------
//
// ---
void PostProcess::openModel()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    const QString lastUserPath;
    QStringList filters = QtVision::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getOpenFileName(this, tr("Open Models"), lastUserPath, oneLineFilters);
#else 
    const QString fileName = QFileDialog::getOpenFileName(this, tr("Open Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (!fileName.isEmpty())
    {
        emit setVisibleProgress(true);
        if (m_pSegModel != nullptr)
        {
            pTopSegment->RemoveSegment(m_pSegModel);
            VSN_DELETE_AND_NULL(m_pSegModel);
            m_pTableListWidget->clear();
        }

        if (m_ptrModel != nullptr)
            m_ptrModel.reset();
    }
    else
        return;

    if (m_ptrModel != nullptr)
        Q_ASSERT(false);

    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    m_ptrModel = new MbModel();
    loadMergeAllFile(fileName);
}

//-----------------------------------------------------------------------------
//
// ---
void PostProcess::saveModel()
{
    if (m_ptrModel == nullptr)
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
        readRes = c3d::ExportIntoFile(*m_ptrModel, c3d::WToPathstring(fileName.toStdWString()));
        if (readRes != cnv_Success)
            vsnWarning("Model write error");
        QApplication::restoreOverrideCursor();
    }
}

//-----------------------------------------------------------------------------
//
// ---
void PostProcess::buildSceneFromModel(const MbItem* pItem, const MbMatrix3D& mx, const WString& text, uint& countGeom)
{
    if (pItem == nullptr)
        return;

    if (pItem->IsA() == st_Solid || pItem->IsA() == st_Mesh)
    {
        MathGroupRepresentation* pGroupRepresentation = groupRepresentation();
        double mathSag = Math::visualSag;
        if (pItem->IsA() == st_Mesh)
        {
            if (m_bUniteVerProcess)
            {
                UniteVerticesProcess uniteVerProcess;
                uniteVerProcess.StartProcess((MbMesh*)(pItem));
                m_lstInfoProcess.add(uniteVerProcess.GetInfoProcess());
            }
//            BuildVertexNormalsProcess buildNormsProcess;
//            buildNormsProcess.StartProcess((MbMesh*)(pItem));
            BuildUVMappingProcess uvMappingProcess;
            uvMappingProcess.StartProcess((MbMesh*)(pItem), BuildUVMappingProcess::Cylinder);
        }
        
        MathGroupItem* pGroupItem = pGroupRepresentation->AddItem(pItem, mx, mathSag);
        WString name = text;
        if (name.IsEmpty())
            name = GetNameMathItem(pItem);
        pGroupItem->SetText(name);

        countGeom++;
    }
    else if (pItem->IsA() == st_Instance)
    {
        WString name = GetNameMathItem(pItem);
        const MbInstance* pInstance = (const MbInstance*)pItem;
        buildSceneFromModel(pInstance->GetItem(), pInstance->GetPlacement().GetMatrixFrom() * mx, name, countGeom);
    }
    else if (pItem->IsA() == st_Assembly)
    {
        const MbAssembly* pAssembly = (const MbAssembly*)pItem;
        for (size_t i = 0, iCount = pAssembly->ItemsCount(); i < iCount; i++)
            buildSceneFromModel(pAssembly->GetItem(i), mx, text, countGeom);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void PostProcess::loadSceneFromModel(const MbModel* pModel)
{
    VSN_ASSERT(pModel != nullptr);
    m_lstInfoProcess.clear();
    uint countGeom = 0;
    MbMatrix3D mx;
    MbModel::ItemConstIterator drawIter(pModel->CBegin());
    MbModel::ItemConstIterator drawEnd(pModel->CEnd());
    for (; drawIter != drawEnd; ++drawIter)
        buildSceneFromModel(*drawIter, mx, String(), countGeom);
}

//-----------------------------------------------------------------------------
//
// ---
void PostProcess::loadMergeAllFile(const QString& fileName)
{
    if (fileName.isEmpty())
        return;
    ConvConvertorProperty3D convProperties;
    convProperties.enableAutostitch = true;
    convProperties.autostitchPrecision = Math::visualSag;
    convProperties.fileName = c3d::WToPathstring(fileName.toStdWString());
    if (!(c3d::ImportFromFile(*m_ptrModel, c3d::WToPathstring(fileName.toStdWString()), 
          &convProperties, nullptr) == cnv_Success))
    {
        m_ptrModel.reset();
        return;
    }

    {
        emit resetProgress();
        emit setVisibleProgress(false);
    }

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    MathGroupRepresentation* pGroupGeometry = new MathGroupRepresentation();
    m_pSegModel = new SceneSegment(pGroupGeometry, pTopSegment);

    loadSceneFromModel(m_ptrModel);
    Object::Connect(pGroupGeometry, &MathGroupRepresentation::OnBuildCompleted, 
        this, &PostProcess::slotFinishBuildRep);
}

//-----------------------------------------------------------------------------
// 
// ---
MathGroupRepresentation* PostProcess::groupRepresentation() const
{
    MathGroupRepresentation* pGroupRepresentation = vobject_cast<MathGroupRepresentation*>(m_pSegModel->GetRepresentation());
    return pGroupRepresentation;
}

//-----------------------------------------------------------------------------
//
// ---
QTableWidget* PostProcess::createGeometryList(QWidget* parent)
{
    m_pTableListWidget = new QTableWidget(parent);
    m_pTableListWidget->setShowGrid(true);
    m_pTableListWidget->setWordWrap(false);

    QHeaderView* vHeader = m_pTableListWidget->verticalHeader();
    vHeader->setVisible(false);

    m_pTableListWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_pTableListWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_pTableListWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_pTableListWidget->setSelectionMode(QAbstractItemView::NoSelection);
    return m_pTableListWidget;
}

//-----------------------------------------------------------------------------
//
// ---
void PostProcess::stateUniteVerticesChanged(int state)
{
    m_bUniteVerProcess = state == Qt::Checked;
}

//-----------------------------------------------------------------------------
// 
// ---
void PostProcess::fillGeometryList()
{
    m_pTableListWidget->setCurrentItem(nullptr);
    m_pTableListWidget->clear();

    if (m_bUniteVerProcess)
    {
        m_pTableListWidget->setColumnCount(4);
        m_pTableListWidget->setColumnWidth(0, 280);
        m_pTableListWidget->setSelectionMode(QAbstractItemView::NoSelection);

        QFontMetrics fm = m_pTableListWidget->fontMetrics();
        int height = fm.height();

        QTableWidgetItem* meshHeaderItem = new QTableWidgetItem(tr("Mesh"));
        QRect rcItem = fm.boundingRect(meshHeaderItem->text());
        m_pTableListWidget->setColumnWidth(0, rcItem.width());
        m_pTableListWidget->setHorizontalHeaderItem(0, meshHeaderItem);

        QTableWidgetItem* verticesHeaderInItem = new QTableWidgetItem(tr("Vertices_In"));
        rcItem = fm.boundingRect(verticesHeaderInItem->text());
        m_pTableListWidget->setColumnWidth(1, rcItem.width() + height);
        m_pTableListWidget->setHorizontalHeaderItem(1, verticesHeaderInItem);

        QTableWidgetItem* verticesHeaderOutItem = new QTableWidgetItem(tr("Vertices_Out"));
        rcItem = fm.boundingRect(verticesHeaderOutItem->text());
        m_pTableListWidget->setColumnWidth(2, rcItem.width() + height);
        m_pTableListWidget->setHorizontalHeaderItem(2, verticesHeaderOutItem);

        QTableWidgetItem* verticesHeaderPercentItem = new QTableWidgetItem(tr("%"));
        rcItem = fm.boundingRect("XXXXXX");
        m_pTableListWidget->setColumnWidth(3, rcItem.width() + height * 2);
        m_pTableListWidget->setHorizontalHeaderItem(3, verticesHeaderPercentItem);

        auto lstInfoProcess = m_lstInfoProcess;
        m_pTableListWidget->setRowCount(lstInfoProcess.size());

        int row = 0;
        for (auto it = lstInfoProcess.begin(); it != lstInfoProcess.end(); ++it)
        {
            m_pTableListWidget->setRowHeight(row, height);

            UniteVerticesProcess::InfoProcess infoProcess = (*it);
            QTableWidgetItem* pGeometryIndexItem = new QTableWidgetItem();
            pGeometryIndexItem->setText(QString().number(infoProcess.meshIndex));
            pGeometryIndexItem->setTextAlignment(Qt::AlignCenter);
            m_pTableListWidget->setItem(row, 0, pGeometryIndexItem);

            QTableWidgetItem* pGeometryVerticesInItem = new QTableWidgetItem();
            pGeometryVerticesInItem->setText(QString().number(infoProcess.countVertices));
            pGeometryVerticesInItem->setTextAlignment(Qt::AlignCenter);
            m_pTableListWidget->setItem(row, 1, pGeometryVerticesInItem);

            QTableWidgetItem* pGeometryVerticesOutItem = new QTableWidgetItem();
            pGeometryVerticesOutItem->setText(QString().number(infoProcess.countUniqueVertices));
            pGeometryVerticesOutItem->setTextAlignment(Qt::AlignCenter);
            m_pTableListWidget->setItem(row, 2, pGeometryVerticesOutItem);

            QTableWidgetItem* pGeometryPercentItem = new QTableWidgetItem();
            pGeometryPercentItem->setText(QString().number(infoProcess.percent, 'g', 4));
            pGeometryPercentItem->setTextAlignment(Qt::AlignCenter);
            m_pTableListWidget->setItem(row, 3, pGeometryPercentItem);

            ++row;
        }
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void PostProcess::slotFinishBuildRep()
{
    QApplication::restoreOverrideCursor();
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    fillGeometryList();
    update();
}
