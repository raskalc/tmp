#include "directmodeler.h"
#include <action_direct.h>

#include <last.h>

//-----------------------------------------------------------------------------
// Constructor
// ---
DirectModeler::DirectModeler(SelectionManagerPtr ptrSelectionManager, SPtr<MbModel> model, QtOpenGLSceneWidget* widget, double visualSag = Math::visualSag)
    : m_ptrModel(model)
    , m_ptrWidget(widget)
    , m_ptrSegment(nullptr)
    , m_ptrRepresentation(nullptr)
    , m_ptrSelectionManager(ptrSelectionManager)
    , m_ptrSceneWidget(nullptr)
    , m_ptrWidgetModel(nullptr)
    , m_ptrEditedFace(nullptr)
    , m_ptrEditedSolid(nullptr)
    , m_place(MbPlacement3D())
    , m_visualSag(visualSag)
{
    // Initialization of processes 
    Init();
    // Linking the Body Transform End Signal to the Graphics Window Widget Update Slot
    Object::Connect(this, &DirectModeler::FaceChangingComplete, m_ptrWidget, &QtOpenGLSceneWidget::updateWidget);
}

//-----------------------------------------------------------------------------
// Destructor
// ---
DirectModeler::~DirectModeler()
{
    // Removing the link of the Body Transform End Signal to the Graphics Window Widget Update Slot
    Object::Disconnect(this, &DirectModeler::FaceChangingComplete, m_ptrWidget, &QtOpenGLSceneWidget::updateWidget);
    // Updating the body in the model object
    UpdateModel();

    // Deleting a Manipulator Widget
    if (m_ptrSceneWidget)
    {
        m_ptrSceneWidget->SetVisible(false);
        delete m_ptrSceneWidget;
        m_ptrSceneWidget = nullptr;
    }
    // Updating the graphics window widget
    m_ptrWidget->update();
}

//-----------------------------------------------------------------------------
// Initializing the operation of applying an indent to a face
// ---
void DirectModeler::Init()
{
    // Getting a selected body face for editing
    if (GetEditedFace())
    {
        // If the face is obtained, we create the widget-manipulator
        CreateWidgetProcess();
        // Setting the position of the manipulator widget
        InitWidgetPosition();
        m_ptrWidget->update();
    }
}

//-----------------------------------------------------------------------------
// Creating a geometric model of a manipulator widget
// ---
void DirectModeler::CreateWidgetModel()
{
    // Creating a geometric model of a manipulator widget
    m_ptrWidgetModel = Widget3DModelPtr(new Widget3DModel());
    {
        float l = 20.0f;
        float ln = l * 1.4f;
        // Adding geometric primitives to a model
        m_ptrWidgetModel->AddSphere(0, Point3DF( 0,0,0 ), 4.8f, Color(20, 140, 200));
        m_ptrWidgetModel->AddCylinder(0, Point3DF(0,0,l ), Point3DF(0,0,0 ), 2.8f, Color(20, 140, 200));
        m_ptrWidgetModel->AddCone(0, Point3DF(0,0,l ), Point3DF(0,0,ln ), 6, Color(20, 140, 200));
    }
}

//-----------------------------------------------------------------------------
// Replacing the original body in the model with the modified one
// ---
void DirectModeler::UpdateModel()
{
    m_ptrModel->ReplaceItem(*m_ptrInitialSolid, *m_ptrEditedSolid, true);
}

//-----------------------------------------------------------------------------
// Selecting an editable face in an updated body
// ---
void DirectModeler::HighlightUpdatedFace()
{
    // Search for a face in the created body that has the same name as the face being edited in the source body
    MbFace* face = m_ptrEditedSolid->FindFaceByName(m_ptrEditedFace->GetName());
    if (face) 
    {
        m_ptrEditedFace = face;
        // Getting the display geometry of the created body
        MathBaseGeometry* mathGeometry = dynamic_cast<MathBaseGeometry*>(m_ptrRepresentation->GetGeomAt(0));
        if (mathGeometry != nullptr) 
        {
            // Finding the id of the display primitive, by the hash of the face name
            MathBaseGeometry::InfoPrimitive id = mathGeometry->QueryGeomByMath(face->GetName().Hash());
            // Selection of the found primitive
            m_ptrSelectionManager->Select(m_ptrSegment->GetUniqueKey(), 0, id.m_id);
        }
    }
}

//-----------------------------------------------------------------------------
// Getting a selected body face for editing
// ---
bool DirectModeler::GetEditedFace()
{
    // Getting all selected objects
    auto lstItem = m_ptrSelectionManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        if (InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(*it)) 
        {
            // Getting a pointer to the mathematical object of the selected geometry
            MbItem* tempMathItem = const_cast<MbItem*>(item->GetMathItem());
            if (m_ptrEditedSolid == nullptr)
            {
                // If the object type is a MbSolid
                if (tempMathItem->IsA() == st_Solid)
                {
                    // Saving the original object
                    m_ptrInitialSolid = static_cast<MbSolid*>(tempMathItem);
                    // The current editable object is equal to the original
                    m_ptrEditedSolid = m_ptrInitialSolid;
                    // Getting a representation of an object in the graphics window
                    m_ptrRepresentation = dynamic_cast<MathRepresentation*>(item->GetGeometryItem()->GetParent());
                    Q_ASSERT(m_ptrRepresentation != nullptr);
                    if (m_ptrRepresentation != nullptr)
                    {
                        // Setting the rebuilding type
                        m_ptrRepresentation->SetBuildType(CommandType::Synchronous);
                    }
                    // Getting the scene segment containing the selected object
                    m_ptrSegment = item->GetSceneSegment();
                }
            }

            if (m_ptrEditedSolid != nullptr)
            {
                // Getting the id of the selected face
                uint32 id = item->GetMathPrimitive();
                if (id != UNDEFINED_SNAME) 
                {
                    // Getting a pointer to the selected face
                    const MbFace* face = m_ptrEditedSolid->FindFaceByHash(id);
                    if (face != nullptr) 
                    {
                        m_ptrEditedFace = const_cast<MbFace*>(face);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

//-----------------------------------------------------------------------------
// Create a manipulator widget process
// ---
void DirectModeler::CreateWidgetProcess()
{
    // If the manipulator widget has not been created yet
    if (!m_ptrSceneWidget) {
        // Creating a geometry of the widget
        CreateWidgetModel();
        // Creating a manipulator widget
        m_ptrSceneWidget = new SceneWidget(m_ptrWidget->graphicsScene(), m_ptrWidgetModel);

        // Create a process for moving a widget along a straight line segment
        MoveWidgetProcess* process = new MoveWidgetProcess(nullptr);
        {
            process->SetLocator(new CurveScreenCoordLocator(SPtr<MbCurve3D>(new MbLine3D({}, MbCartPoint3D{ 0, 0, 1 })), process));
            process->SetConvertPlacement(WidgetConvertPlacements::Widget);
        }
        // Applying a process to a manipulator widget
        m_ptrSceneWidget->AssignProcess(0, process);
        m_ptrSceneWidget->SetCustomKey(NodeKey(0));
        // Binding the widget's move event to the body face modification function
        Object::Connect(m_ptrSceneWidget, &SceneWidget::OnModified, this, &DirectModeler::slotWidgetModified);
    }
}

//-----------------------------------------------------------------------------
// Setting the position of the manipulator widget
// ---
void DirectModeler::InitWidgetPosition()
{
    MbCartPoint3D widgetPosition;
    MbVector3D widgetVector;
    // Getting a point on an edited face and a normal vector at that point
    m_ptrEditedFace->GetAnyPointOn(widgetPosition, widgetVector);
    // Normalization of vector
    widgetVector.Normalize();
    // Creation of a coordinate system at a given point. The Z vector of the coordinate system is directed along the face normal
    m_place = MbPlacement3D(widgetPosition, widgetVector);
    // Getting the matrix of the segment in which the body is located
    Matrix3DF segmentMatrix = m_ptrSegment->GetAbsoluteMatrix();
    // Applying a segment matrix to a coordinate system
    m_place.Transform(segmentMatrix);
    // Initialization of the position of the widget-manipulator, according to the matrix of the coordinate system
    m_ptrSceneWidget->Init(m_place.GetMatrixFrom());
    // Setting widget visibility
    m_ptrSceneWidget->SetVisible(true);
}

//-----------------------------------------------------------------------------
// Applying a specified offset to an editable face
// ---
bool DirectModeler::OffsetFace(double offset)
{
    RPArray<MbFace> faces;
    faces.push_back(m_ptrEditedFace);
    MbResultType resType = rt_Error;
    // Specifying face modification options
    ModifyValues params;
    params.way = MbeModifyingType::dmt_Offset;
    params.direction.Init(0, 0, offset);
    MbSNameMaker operNames(ct_ShellSolid, MbSNameMaker::i_SideNone, 0);
    MbSolid* resultSolid = nullptr;
    // Face modification
    resType = FaceModifiedSolid(*m_ptrEditedSolid, cm_Copy, params, faces, operNames, resultSolid);
    // If the modification of face was successful
    if (resType == rt_Success) 
    {
        // Replacing the original body with the transformed one for the next iteration
        m_ptrEditedSolid = resultSolid;
        // Setting a new geometric object to the representation and setting necessary value of the visual sag
        m_ptrRepresentation->SetMathItem(m_ptrEditedSolid, m_visualSag);
        // Selecting a face in a new body that matches a face in the original body
        HighlightUpdatedFace();
        emit FaceChangingComplete();
        return true;
    }
    return false;
}

//-----------------------------------------------------------------------------
// Slot called when the position of the manipulator widget changes
// ---
void DirectModeler::slotWidgetModified(SceneWidget* item)
{
    // Calculation of the displacement of the widget-manipulator along the Z axis
    MbCartPoint3D tempPoint;
    tempPoint.Init(item->GetOrigin());
    tempPoint.Transform(m_place.GetMatrixInto());
    double shift = tempPoint.z;
    // If the offset application to the face was successful
    if (OffsetFace(shift)) 
    {
        // Moving the manipulator widget
        m_place.Move(m_place.GetAxisZ().GetNormalized() * shift);
    }
    // Setting a new widget position
    item->Init(m_place.GetMatrixFrom());
}
