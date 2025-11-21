#include "simpleEditorWidget.h"
#include <vsn_geometryrep.h>
#include <QFileDialog>
#include <conv_predefined.h>
#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>
#include "breprecognizer.h"
#include "faceremover.h"

#include <last.h>


//-----------------------------------------------------------------------------
// Constructor
// ---
SimpleEditorWidget::SimpleEditorWidget()
    : m_ptrModel(nullptr)
    , m_ptrSceneGenerator(std::make_shared<SceneGenerator>())
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
    , m_ptrDirectModeler(nullptr)
    , m_visualSag(0.05)
{
}

//-----------------------------------------------------------------------------
// Destructor
// ---
SimpleEditorWidget::~SimpleEditorWidget()
{
}

//-----------------------------------------------------------------------------
// Initializing OpenGL Resources and the Window Client Area
// ---
void SimpleEditorWidget::initializeGL()
{
    // Calling parent class initialization function
    QtOpenGLSceneWidget::initializeGL();
    // Setting the window background color
    viewport()->SetGradientBackgroundColour(topColor, bottomColor);
    // Setting the camera position
    viewport()->GetCamera()->SetPosition(Point3DF(-0.10f, 0.f, 500.f));
    // Setting the main scene light
    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-10.0, -1.0, -10.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));

    graphicsView()->SetOrientationUpVector(Vector3DF::zAxis);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    graphicsView()->SetSmoothTransition(true);
    // Creation of processes of rotating, zooming and panning
    createProcessesCameraControls(graphicsEngine());
    // Adjusting the selection manager
    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(objectPickSelection());
    // Multiple selection allowed
    m_ptrSelectManager->SetSelectionMode(SelectionManager::MultiSelection);
    // Dynamic highlighting of objects
    m_ptrSelectManager->SetDynamicHighlighting(true);
    // Setting the type of selected objects
    m_ptrSelectManager->SetBodySelectionEnabled(false);
    m_ptrSelectManager->SetFaceSelectionEnabled(true);
    m_ptrSelectManager->SetEdgeSelectionEnabled(false);
    m_ptrSelectManager->SetVertexSelectionEnabled(false);
    // Update window on changing a selected object
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
}

//-----------------------------------------------------------------------------
// Opening a model from a file
// ---
void SimpleEditorWidget::slotOpenModel()
{
    const QString lastUserPath;
    // Getting a string with the types of loaded files
    QStringList filters = openSaveFilters();
    QString oneLineFilters = filters.join("\n");
    // Calling the file selection dialog
#ifdef Q_OS_WIN
    const QString file = QFileDialog::getOpenFileName(this, tr("Select Models"), lastUserPath, oneLineFilters);
#else 
    const QString file = QFileDialog::getOpenFileName(this, tr("Select Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    // If the filename is received
    if (!file.isEmpty()) {
        // Getting the root segment of the scene
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        if (pTopSegment != nullptr) {
            // Removing all child segments
            pTopSegment->RemoveChildren();
        }
        // Deleting the model object
        m_ptrModel.reset();
    }
    else
        return;
    if (m_ptrModel != nullptr)
        Q_ASSERT(false);
    // Setting the waiting cursor
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    // Stopping DirectModeler if it is in use
    m_ptrDirectModeler.reset();
    // Loading geometry from a file
    loadFile(file);
}

//-----------------------------------------------------------------------------
// Loading a file, initializing the m_ptrModel field and starting the creation of a scene display graph
// ---
void SimpleEditorWidget::loadFile(const QString& fileName)
{
    // Creating a new model
    m_ptrModel = new MbModel();
    // Setting up import options
    ConvConvertorProperty3D convProperties;
    convProperties.enableAutostitch = true;
    convProperties.autostitchPrecision = Math::visualSag;
    convProperties.fileName = c3d::WToPathstring(fileName.toStdWString());
    auto res = c3d::ImportFromFile(*m_ptrModel, c3d::WToPathstring(fileName.toStdWString()), &convProperties, nullptr);

    // Import model from file
    if (res != cnv_Success)
    {
        // If the import fails, delete the model object
        m_ptrModel.reset();
        Q_ASSERT(false);
    }

    if (m_ptrModel != nullptr) 
    {
        // Getting the root segment of the scene
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        if (pTopSegment != nullptr) 
        {
            // We bind the end of geometry construction event to the slotFinishBuildRep slot
            ProgressBuild* pProgressBuild = m_ptrSceneGenerator->CreateProgressBuild();
            Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &SimpleEditorWidget::slotFinishBuildRep);
            // Passing to the SceneGenerator a pointer to the model and the root segment of the scene
            m_ptrSceneGenerator->CreateSceneSegment(m_ptrModel, pTopSegment);
            // Setting the visual sag
            m_ptrSceneGenerator->SetVisualSag(m_visualSag);
            // We start the process of building a geometry display graph
            m_ptrSceneGenerator->StartBuildGeometry(VSN::CommandType::Threaded);
        }
    }
}

//-----------------------------------------------------------------------------
// Finishing the construction of the scene display graph by the SceneGenerator object
// ---
void SimpleEditorWidget::slotFinishBuildRep()
{
    // Recovering of the cursor
    QApplication::restoreOverrideCursor();
    // Deselecting all objects
    m_ptrSelectManager->UnselectAll();
    // Setting the view size by the model
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    // View update
    update();
}

//-----------------------------------------------------------------------------
// Saving the Model to a File
// ---
void SimpleEditorWidget::slotSaveModel()
{
    if (m_ptrModel == nullptr)
        return;
    const QString lastUserPath;
    // Getting a string with the types of saved files
    QStringList filters = openSaveFilters();
    QString oneLineFilters = filters.join("\n");
    // Calling the file selection dialog
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Model"), lastUserPath, oneLineFilters);
#else 
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save Model"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    // If the filename is received
    if (!fileName.isEmpty()) 
    {
        // Setting the waiting cursor
        QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        // Stopping DirectModeler if it is in use
        m_ptrDirectModeler.reset();
        MbeConvResType readRes = cnv_Success;
        // Export the model to a file
        readRes = c3d::ExportIntoFile(*m_ptrModel, c3d::WToPathstring(fileName.toStdWString()));
        if (readRes != cnv_Success)
            vsnWarning("Model write error");
        // Recovering of the cursor
        QApplication::restoreOverrideCursor();
    }
}

//-----------------------------------------------------------------------------
// Setting the highlighting mode for objects under the cursor with a VSN::ObjectPickSelection object
// ---
void SimpleEditorWidget::setObjectPickerState(bool state)
{
    // Setting the highlight state when you are "above the object"
    objectPickSelection()->SetHoverEnabled(state);
    // Setting the state for all processes of the ObjectPickSelection object
    auto lst = objectPickSelection()->GetFindProcesses();
    for (PrBasicFindSelect* it : lst)
        it->SetEnabled(state);
}

//-----------------------------------------------------------------------------
// Convert selected mesh to B-Rep
// ---
void SimpleEditorWidget::slotRecognizeBRep()
{
    // Turn off object highlighting when the mouse is over an object
    setObjectPickerState(false);
    // Stopping DirectModeler if it is in use
    m_ptrDirectModeler.reset();
    // Creating a BRepRecognizer object
    std::unique_ptr<BRepRecognizer> recognizer = std::make_unique<BRepRecognizer>(m_ptrSelectManager, m_ptrModel, this, m_visualSag);
    // Convert selected mesh to B-Rep format
    recognizer->RecognizeSelectedItems();
    // Turn on object highlighting when the mouse is over an object
    setObjectPickerState(true);
}

//-----------------------------------------------------------------------------
// Deleting a Highlight Face of a Body
// ---
void SimpleEditorWidget::slotRemoveFace()
{
    // Turn off object highlighting when the mouse is over an object
    setObjectPickerState(false);
    // Stopping DirectModeler if it is in use
    m_ptrDirectModeler.reset();
    // Creating a FaceRemover object
    std::unique_ptr<FaceRemover> remover = std::make_unique<FaceRemover>(m_ptrSelectManager, m_ptrModel, this, m_visualSag);
    // Deleting selected faces
    remover->RemoveSelectedFace();
    // Turn on object highlighting when the mouse is over an object
    setObjectPickerState(true);
}

//-----------------------------------------------------------------------------
// Applying an indent to a selected face of a body
// ---
void SimpleEditorWidget::slotDirectModeling()
{
    if (m_ptrModel != nullptr)
    {
        // Если объект DirectModeler еще не создан 
        if (m_ptrDirectModeler == nullptr)
        {
            if (m_ptrSelectManager->GetSelectedObjectCount() > 0)
            {
                // Creating a DirectModeler Object
                m_ptrDirectModeler = std::make_unique<DirectModeler>(m_ptrSelectManager, m_ptrModel, this, m_visualSag);
                // Turn off object highlighting when the mouse is over an object
                setObjectPickerState(false);
            }
        }
        else 
        {
            // Removing the DirectModeler object
            m_ptrDirectModeler.reset();
            // Turn on object highlighting when the mouse is over an object
            setObjectPickerState(true);
        }
    }
}
