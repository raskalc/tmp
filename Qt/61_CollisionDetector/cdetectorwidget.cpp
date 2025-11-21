//////////////////////////////////////////////////////////////////////////////////////////
//
// Виджет демонстрирующий сцену со сборкой.
//
//////////////////////////////////////////////////////////////////////////////////////////

#include "cdetectorwidget.h"

#include <QFileDialog>
#include <qt_aboutscenewidget.h>

#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>

#include "collisiondetector.h"
#include "prreposition.h"
#include "prinsertItem.h"
#include "prbase.h"
#include "reporter.h"
#include "prdistancemeasure.h"
#include "prcheckcollisions.h"

#include <last.h>

//---------------------------------------------------------------------------------------
//
// ---
static void vsn_selectSegment(SelectionManagerPtr ptrSelectManager, SceneSegment* pSegment)
{
    if (pSegment->GetRepresentation() == nullptr)
    {
        for (SceneSegment* pSegmentItem : pSegment->GetChildSegments())
        {
            if (pSegmentItem->GetRepresentation() == nullptr)
                vsn_selectSegment(ptrSelectManager, pSegmentItem);
            else
                ptrSelectManager->Select(pSegmentItem->GetUniqueKey());
        }
    }
}

//----------------------------------------------------------------------------------------
//
// ---
static bool IsCDetectorProcess(const PrBase* proc)
{
    return dynamic_cast<const PrDistanceMeasure*>(proc) != nullptr ||
           dynamic_cast<const PrCheckCollisions*>(proc) != nullptr;
}

//----------------------------------------------------------------------------------------
//
// ---
static bool IsRepositionProcess(const PrBase* proc)
{
    return dynamic_cast<const PrReposition*>(proc) != nullptr;
}

//---------------------------------------------------------------------------------------
// 
// ---
CDetectorSceneWidget::CDetectorSceneWidget(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_pReporter(nullptr)
    , m_pTextEdit(nullptr)
    , m_pModel(nullptr)
    , m_pCurrentProcess(nullptr)
    , m_backgroundProcesses()
    , m_pSelectManager(std::make_shared<SelectionManager>())
    , m_pModelSeg(nullptr)
    , m_pCurrentSeg(nullptr)
    , m_pCollisionDetector(nullptr)
{
    m_pModel = new MbModel;
    m_pCollisionDetector = std::make_shared<CollisionDetector>(UniteToMainAssembly(m_pModel));
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom  | QtVision::pt_Rotate;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);
}

//---------------------------------------------------------------------------------------
// 
// ---
CDetectorSceneWidget::~CDetectorSceneWidget()
{
    delProcesses();
}

//---------------------------------------------------------------------------------------
// 
// ---
QTextEdit* CDetectorSceneWidget::textEdit()
{
    if (m_pTextEdit == nullptr)
    {
        m_pTextEdit = new QTextEdit(this);
        m_pTextEdit->setFontPointSize(12);
        m_pTextEdit->setFontFamily("Consolas");
    }
    if (m_pReporter == nullptr)
    {
        m_pReporter = new Reporter(*collisionDetector(), this);
        QObject::connect(m_pReporter, &Reporter::addDistance, m_pTextEdit, &QTextEdit::append);
        QObject::connect(m_pReporter, &Reporter::addCollisionsState, m_pTextEdit, &QTextEdit::append);
    }
    return m_pTextEdit;
}

//---------------------------------------------------------------------------------------
// 
// ---
void CDetectorSceneWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0, -1.0, -1.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);

    GlobalFlags::SetPixelCullingEnabled(true);
    GlobalFlags::SetFaceCulling(CullFaces::Back);
    graphicsView()->SetOrientationUpVector(Vector3DF::zAxis);
    graphicsView()->SetSmoothTransition(true);

    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->SetPixelCullingSize(25);
    mainLight()->SetDoubleSided(false);

    uint nFactor = 2.0;
    uint a, b, c, d, e, f,h;
    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    pMarker->GetRepOptionTriad(a, b, c, d, e, f, h);
    pMarker->SetRepOptionTriad(nFactor *a, nFactor *b, nFactor * c, nFactor *d, nFactor * e, nFactor * f, nFactor * h);

    ObjectPickSelection* pPickSelection = objectPickSelection();
    m_pSelectManager->SetCustomSelectionColor(Color(255, 0, 0));
    m_pSelectManager->SetSceneContent(sceneContent());
    m_pSelectManager->SetObjectPickSelection(pPickSelection);
    m_pSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    m_pSelectManager->SetBodySelectionEnabled(true);
    m_pSelectManager->SetDynamicHighlighting(false);
    Object::Connect(m_pSelectManager.get(), &SelectionManager::signalStateModified,
                    this, &QtOpenGLWidget::updateWidget);
    Object::Connect(m_pSelectManager.get(), &SelectionManager::signalCurrentItemsModified,
                    this, &CDetectorSceneWidget::slotCurrentItemsModified);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    viewCommands(Select);
}

//---------------------------------------------------------------------------------------
// 
// ---
void CDetectorSceneWidget::slotUpdateCommands()
{
    if (m_pCurrentProcess != nullptr)
    {
        QWidget* parentWidget = qobject_cast<QWidget*>(parent());
        for (QAction* pAction : parentWidget->actions())
        {
            const Commands value = static_cast<Commands>(pAction->property("Commands").toInt());
            if (value == Save)
                pAction->setEnabled(m_pModel != nullptr && m_pModel->ItemsCount() > 0);
            else if (value == Cancel)
                pAction->setEnabled(m_pCurrentProcess->IsReady());
            else if (value == Comfirm)
                pAction->setEnabled(m_pCurrentProcess->IsReady());
            else if (value == DistanceMeasure)
                pAction->setEnabled(m_pModel->ItemsCount() > 0);
            else if (value == CheckCollisions)
                pAction->setEnabled(true);

            if (pAction->isCheckable())
            {
                const bool isChecked = value == static_cast<Commands>(m_pCurrentProcess->GetCustomKey().GetKey());
                pAction->setChecked(isChecked);
            }
        }
    }
}

//---------------------------------------------------------------------------------------
//
// ---
void CDetectorSceneWidget::slotCurrentItemsModified(std::list<SelectionItem*>&, std::list<SelectionItem*>& newItems)
{
    if (IsCDetectorProcess(m_pCurrentProcess))
        return;

    for (SelectionItem* newItem : newItems)
    {
        if (auto* item = dynamic_cast<InstSelectionItem*>(newItem))
        {
            if (const SceneSegment* pSegment = item->GetSceneSegment())
            {
                if (SceneSegment* pModelSegment = assemblySegment())
                {
                    for (SceneSegment* child : pModelSegment->GetChildSegments())
                    {
                        auto subSegments = child->FindChildren<SceneSegment*>(String(), VSN::FindAllNestedChildren);
                        if (subSegments.contains((SceneSegment*)pSegment))
                        {
                            m_pCurrentSeg = child;
                            break;
                        }
                    }
                }
            }
        }
    }
    m_pSelectManager->UnselectAll();
    if (m_pCurrentSeg != nullptr)
    {
        vsn_selectSegment(m_pSelectManager, m_pCurrentSeg);
    }
    emit signalCurrentObjectModified(m_pCurrentSeg);
}

//---------------------------------------------------------------------------------------
//
// ---
QString CDetectorSceneWidget::openSelectModel()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    const QString lastUserPath;
    QStringList filters;
    filters.append("Files *.c3d");
    filters.append("File C3D (*.c3d)");
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    QString file = QFileDialog::getOpenFileName(this, tr("Select Models"), lastUserPath, oneLineFilters);
#else 
    QString file = QFileDialog::getOpenFileName(this, tr("Select Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    return file;
}

//---------------------------------------------------------------------------------------
//
// ---
void CDetectorSceneWidget::viewCommands(Commands cmd)
{
    Commands value = cmd;
    if (value == None)
    {
        QObject* action = sender();
        value = static_cast<Commands>(action->property("Commands").toInt());
    }
    switch (value)
    {
        case CDetectorSceneWidget::Open:
        {
            viewCommands(CDetectorSceneWidget::Select);
            loadModel();
            break;
        }
        case CDetectorSceneWidget::Save:
        {
            viewCommands(CDetectorSceneWidget::Select);
            saveModel();
            break;
        }
        case CDetectorSceneWidget::Select:
        {
            m_pCurrentSeg = nullptr;
            if (m_pCurrentProcess != nullptr)
            {
                m_pCurrentProcess->CancelObject();
                std::for_each(m_backgroundProcesses.begin(), m_backgroundProcesses.end(), [](PrBase* pr) {pr->CancelObject();});
            }
            delProcesses();
            m_pCurrentProcess = new PrBase(this);
            m_pCurrentProcess->SetCustomKey(NodeKey(CDetectorSceneWidget::Select));
            break;
        }
        case CDetectorSceneWidget::Comfirm:
        {
            if (m_pCurrentProcess != nullptr)
                m_pCurrentProcess->CreateObject();
            IsCDetectorProcess(m_pCurrentProcess) ? viewCommands(CDetectorSceneWidget::Reposition)
                                                  : viewCommands(CDetectorSceneWidget::Select);
            break;
        }
        case CDetectorSceneWidget::InsertItem:
        {
            QString fileName = openSelectModel();
            if (!fileName.isEmpty())
            {
                delProcesses();
                bool bRuning = false;
                m_pCurrentProcess = new PrInsertItem(c3d::WToPathstring(fileName.toStdWString()), this, bRuning);
                if (!bRuning)
                    viewCommands(CDetectorSceneWidget::Select);
            }
            break;
        }
        case CDetectorSceneWidget::DistanceMeasure:
        {
            if (IsRepositionProcess(m_pCurrentProcess))
                VSN_DELETE_AND_NULL(m_pCurrentProcess)
            else
                delProcesses();
            bool bRuning = false;
            m_pCurrentProcess = new PrDistanceMeasure(value, this, bRuning);
            if (!bRuning)
                viewCommands(CDetectorSceneWidget::Select);
            break;
        }
        case CDetectorSceneWidget::CheckCollisions:
        {
            if (IsRepositionProcess(m_pCurrentProcess))
                VSN_DELETE_AND_NULL(m_pCurrentProcess)
            else
                delProcesses();
            bool bRuning = false;
            m_pCurrentProcess = new PrCheckCollisions(value, this, bRuning);
            if (!bRuning)
                viewCommands(CDetectorSceneWidget::Select);
            break;
        }
        case CDetectorSceneWidget::Reposition:
        {
            bool bRuning = false;
            auto* reposition = new PrReposition(value, this, bRuning);
            if (IsCDetectorProcess(m_pCurrentProcess))
            {
                m_backgroundProcesses.push_back(m_pCurrentProcess);
                for (PrBase* cdetProc : m_backgroundProcesses)
                    Object::Connect(reposition, &PrReposition::ObjectTransformed, cdetProc, &PrBase::Evaluate);
            }
            else
            {
                delProcesses();
            }
            m_pCurrentProcess = reposition;
            if (!bRuning)
                viewCommands(CDetectorSceneWidget::Select);
            break;
        }
        default:
            break;
    };
    slotUpdateCommands();
    update();
}

//---------------------------------------------------------------------------------------
// Get the main assembly node.
// ---
SceneSegment* CDetectorSceneWidget::assemblySegment() const
{
    if (m_pModelSeg==nullptr)
        return nullptr;

    if ( const MbAssembly* rootAssm = GetMainAssembly(m_pModel) )
    { 
        auto childList = m_pModelSeg->GetChildSegments();
        // Single assembly node is required.
        if (childList.size() == 1 )  
        { 
            // Check the assembly segment must have property C3D_PATHITEM_ID.
            if (childList.front()->GetProperty(C3D_PATHITEM_ID) == rootAssm->GetItemName() )
                return childList.front();
        }
    }
    return nullptr;
}

//---------------------------------------------------------------------------------------
//
// ---
void CDetectorSceneWidget::rebuildScene()
{
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    SceneGenerator sceneGenerator;
    if (m_pModelSeg != nullptr )
    {
      sceneContent()->GetRootSegment()->RemoveSegment(m_pModelSeg);
      delete m_pModelSeg;
    }
    m_pModelSeg = sceneGenerator.CreateSceneSegment(model(), sceneContent()->GetRootSegment(), false, false);
    sceneGenerator.StartBuildGeometry(CommandType::Synchronous);
    QApplication::restoreOverrideCursor();
}

//---------------------------------------------------------------------------------------
//
// ---
void CDetectorSceneWidget::loadModel()
{
    m_fileName = openSelectModel();
    if (!m_fileName.isEmpty())
    {
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        MbModel model;
        ConvConvertorProperty3D convProperties;
        convProperties.enableAutostitch = true;
        convProperties.autostitchPrecision = Math::visualSag;
        convProperties.fileName = c3d::WToPathstring(m_fileName.toStdWString());
        
        if (c3d::ImportFromFile(model, c3d::WToPathstring(m_fileName.toStdWString()), &convProperties, nullptr) == cnv_Success)
        {
            SPtr<MbAssembly> mainAssm(UniteToMainAssembly(&model));
            if (mainAssm == nullptr)
            {
                // The requirement of the unique main assembly failed to fulfill.
                QApplication::restoreOverrideCursor();
                return; // fail
            }
            if (m_pModel != nullptr)
                m_pModel->DeleteItems();
            
            m_pModel->AddItem(*mainAssm);
            
            QApplication::restoreOverrideCursor();
        }
        else
        {
            QApplication::restoreOverrideCursor();
            return; // fail
        }
    }
    else
        return;
    m_pCurrentSeg = nullptr;
    rebuildScene();
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());

    slotUpdateCommands();
}

//---------------------------------------------------------------------------------------
//
// ---
void CDetectorSceneWidget::saveModel()
{
    const QString lastUserPath = m_fileName;
    QStringList filters;
    filters.append("Files *.c3d");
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
        readRes = c3d::ExportIntoFile(*m_pModel, c3d::WToPathstring(fileName.toStdWString()));
        if (readRes != cnv_Success)
            vsnWarning("Model write error");
        QApplication::restoreOverrideCursor();
    }
}

//----------------------------------------------------------------------------------------
//
// ---
void CDetectorSceneWidget::delProcesses()
{
    VSN_DELETE_AND_NULL(m_pCurrentProcess);
    for (PrBase* proc : m_backgroundProcesses)
    {
        VSN_DELETE_AND_NULL(proc);
    }
    m_backgroundProcesses.clear();
}
