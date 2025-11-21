#include "scenewidget.h"
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QMessageBox>
#include <QCloseEvent>

#include <conv_predefined.h>
#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>

//#include "variantproperty.h"
#include "resource.h"

#include <last.h>

/* SceneWidget */
GraphicSceneWidget::GraphicSceneWidget(QWidget* parent)
    : QtOpenGLSceneWidget(parent)
    , m_isUntitled(true)
    , m_modelEditor(new ModelEditor)
    , m_propertyEditor(new PropertyEditorWidget)
    , m_modelTree(new ModelTree())
    , m_pSceneGenerator(nullptr)
    , m_document(new SceneDocument(this))
{
    Object::Connect(m_modelEditor, &ModelEditor::modelChanged, m_propertyEditor, &PropertyEditorWidget::slotModelChanged);
    setAttribute(Qt::WA_DeleteOnClose);
/*
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom;
    QtVision::createProcessesCameraControls(this, ptTypes);

    PrCameraComplexRotation* m_pProcessRotation = new PrCameraComplexRotation(graphicsScene(), graphicsEngine()->GetTopEssence());
    m_pProcessRotation->SetMouseButtonsActivate({ VSN::mb_RButton });
    m_pProcessRotation->SetAlignedToScreenCenter(false);
*/
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom | QtVision::pt_Rotate;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);
}

//----------------------------------------------------------------------------
// 
// ---
GraphicSceneWidget::~GraphicSceneWidget()
{
    VSN_ASSERT(m_pSceneGenerator == nullptr);
    VSN_DELETE_AND_NULL(m_modelEditor);
    m_modelTree->setVisible(false);
    m_modelTree->setParent(this);

    propertyEditor()->setVisible(false);
    propertyEditor()->setParent(this);

    delete m_propertyEditor;
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    GlobalFlags::SetPixelCullingEnabled(false);
    GlobalFlags::SetFaceCulling(CullFaces::Back);

    graphicsView()->SetOrientationUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->SetPixelCullingSize(25);
    mainLight()->SetDoubleSided(false);

    viewport()->SetGradientBackgroundColour(Color(100, 100, 100), Color(194, 194, 194));
    graphicsView()->SetSmoothTransition(true);
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::newFile()
{
    static int sequenceNumber = 1;
    m_isUntitled = true;
    m_curFile = tr("model%1.c3d").arg(sequenceNumber++);
    setWindowTitle(m_curFile + "[*]");
    connect(document(), &SceneDocument::contentsChanged, this, &GraphicSceneWidget::documentWasModified);
}

//----------------------------------------------------------------------------
// 
// ---
bool GraphicSceneWidget::loadFiles(const QStringList& files)
{
    QGuiApplication::setOverrideCursor(Qt::WaitCursor);
    for (int i = 0, count = files.count(); i < count; ++i)
    {
        QString fileName = files.at(i);
        if (fileName.isEmpty())
            continue;

        MbModel model;
        ConvConvertorProperty3D convProperties;
        convProperties.enableAutostitch = true;
        convProperties.autostitchPrecision = Math::visualSag;
        convProperties.fileName = c3d::WToPathstring(fileName.toStdWString());
        if (c3d::ImportFromFile(model, c3d::WToPathstring(fileName.toStdWString()), &convProperties, nullptr) == cnv_Success)
        {
            document()->model()->AttributesAssign(model);
            m_modelEditor->setModel(m_document->model());
            for (MbModel::ItemIterator iter = model.Begin(), last = model.End(); iter != last; ++iter)
                document()->model()->AddItem(*(*iter));
        }
        else
        {
            QMessageBox::warning(this, tr("Workshop"), tr("Cannot read file %1:\n%2.")
                .arg(fileName).arg("File open error"));
            return false;
        }
        if (files.count() == 1)
            setCurrentFile(fileName);
    }
    QGuiApplication::restoreOverrideCursor();
    connect(document(), &SceneDocument::contentsChanged, this, &GraphicSceneWidget::documentWasModified);
    createScene();
    return true;
}

//----------------------------------------------------------------------------
// 
// ---
bool GraphicSceneWidget::save()
{
    if (m_isUntitled)
        return saveAs();
    else
        return saveFile(m_curFile);
}

//----------------------------------------------------------------------------
// 
// ---
bool GraphicSceneWidget::saveAs()
{
    QString fileName; // = QFileDialog::getSaveFileName(this, tr("Save As"), m_curFile);
//    if (fileName.isEmpty())
//        return false;
    return saveFile(fileName, tr("Save As"));
}

//----------------------------------------------------------------------------
// 
// ---
bool GraphicSceneWidget::saveFile(const QString& fName, const QString& total)
{
    QString fileName = fName;
    if (fileName.isEmpty())
    {
        const QString lastUserPath;
        QStringList filters = Res::openSaveFilters();
        QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
        fileName = QFileDialog::getSaveFileName(this, total.isEmpty() ? tr("Save Model") : total, 
            lastUserPath, oneLineFilters);
#else 
        fileName = QFileDialog::getSaveFileName(this, total.isEmpty() ? tr("Save Model") : total, 
            lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    }
    QString errorMessage; // TODO
    if (!fileName.isEmpty())
    {
        QGuiApplication::setOverrideCursor(Qt::WaitCursor);

        MbeConvResType readRes = cnv_Success;
        readRes = c3d::ExportIntoFile(*m_document->model(), c3d::WToPathstring(fileName.toStdWString()));
        if (readRes != cnv_Success)
            errorMessage = tr("Model write error");
        QGuiApplication::restoreOverrideCursor();
    }

    if (!errorMessage.isEmpty()) 
    {
        QMessageBox::warning(this, tr("Workshop"), errorMessage);
        return false;
    }
    setCurrentFile(fileName);
    return true;
}

//----------------------------------------------------------------------------
// 
// ---
SceneDocument* GraphicSceneWidget::document() const
{ return m_document; }

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::setDocument(SceneDocument* document)
{
    if (m_document != document)
    { 
        m_document = document;
        m_modelEditor->setModel(m_document->model());
    }
}

//----------------------------------------------------------------------------
// 
// ---
QString GraphicSceneWidget::userFriendlyCurrentFile()
{
    return strippedName(m_curFile);
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::closeEvent(QCloseEvent* event)
{
    if (maybeSave())
        event->accept();
    else
        event->ignore();
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::documentWasModified()
{
    setWindowModified(document()->isModified());
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::createScene()
{
    QGuiApplication::setOverrideCursor(Qt::WaitCursor);
    SceneSegment* topSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(topSegment != nullptr);
    m_pSceneGenerator = new SceneGenerator(this);
    ProgressBuild* progressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(progressBuild, &ProgressBuild::BuildAllCompleted, this, &GraphicSceneWidget::slotFinishBuildScene);
    Object::Connect(m_pSceneGenerator, &SceneGenerator::CreateSegmentItem, m_modelTree, &ModelTree::slotAppendItem);
    m_pSceneGenerator->CreateSceneSegment(document()->model(), topSegment, false, false);
    m_pSceneGenerator->StartBuildGeometry();
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::slotFinishBuildScene()
{
    QApplication::restoreOverrideCursor();
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}

//----------------------------------------------------------------------------
// 
// ---
bool GraphicSceneWidget::maybeSave()
{
    if (!document()->isModified())
        return true;
    const QMessageBox::StandardButton ret = QMessageBox::warning(this, tr("Workshop"), 
        tr("'%1' has been modified.\n" "Do you want to save your changes?").arg(userFriendlyCurrentFile()),
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    switch (ret) 
    {
        case QMessageBox::Save:
            return save();
        case QMessageBox::Cancel:
            return false;
        default:
            break;
    }
    return true;
}

//----------------------------------------------------------------------------
// 
// ---
void GraphicSceneWidget::setCurrentFile(const QString& fileName)
{
    m_curFile = QFileInfo(fileName).canonicalFilePath();
    m_isUntitled = false;
    document()->setModified(false);
    setWindowModified(false);
    setWindowTitle(userFriendlyCurrentFile() + "[*]");
}

//----------------------------------------------------------------------------
// 
// ---
QString GraphicSceneWidget::strippedName(const QString& fullFileName)
{
    return QFileInfo(fullFileName).fileName();
}
