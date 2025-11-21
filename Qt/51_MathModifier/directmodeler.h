#pragma once
#include <vsn_selectionmanager.h>
#include <qt_openglwidget.h>
#include <model.h>
#include <solid.h>
#include <topology.h>

using namespace c3d;
using namespace VSN;
using namespace QtVision;

//------------------------------------------------------------------------------
// An object that changes the selected face by applying an offset to it
// ---
class DirectModeler : public Object
{
    VSN_OBJECT(DirectModeler)
public:
    // Constructor
    DirectModeler(SelectionManagerPtr ptrSelectionManager, SPtr<MbModel> model, 
        QtOpenGLSceneWidget* widget, double visualSag);
    // Destructor
    virtual ~DirectModeler();
private:
    // Initializing the operation of applying an indent to a face
    void Init();
    // Creating a geometric model of a manipulator widget
    void CreateWidgetModel();
    // Replacing the original body in the model with the modified one
    void UpdateModel();
    // Selecting an editable face in an updated body
    void HighlightUpdatedFace();
    // Getting a selected body face for editing
    bool GetEditedFace();
    // Create a manipulator widget process
    void CreateWidgetProcess();
    // Setting the position of the manipulator widget
    void InitWidgetPosition();
    // Applying a specified offset to an editable face
    bool OffsetFace(double offset);
    // Slot called when the position of the manipulator widget changes
    void slotWidgetModified(SceneWidget* item);
public:
    // The signal of the end of the calculation of single iteration
    VSN_SIGNAL(Public, FaceChangingComplete, void FaceChangingComplete())
private:
    SPtr<MbModel> m_ptrModel;                         // Geometric model
    SelectionManagerPtr m_ptrSelectionManager;        // SelectManager, an object that provides selection of geometry elements in the graphics window
    QtOpenGLSceneWidget* m_ptrWidget;                 // Graphics area widget
    const SceneSegment* m_ptrSegment;                 // The segment of the scene in which the processed body is located
    MathRepresentation* m_ptrRepresentation;          // MathRepresentation, an object of representation of the processed body 
    SceneWidget* m_ptrSceneWidget;                    // Pointer to the widget manipulator for moving the face
    Widget3DModelPtr m_ptrWidgetModel;                // Geometric model of the widget manipulator
    FaceSPtr m_ptrEditedFace;                         // Editable Face
    SolidSPtr m_ptrEditedSolid;                       // Temporary body with current changes
    SolidSPtr m_ptrInitialSolid;                      // Editable body
    MbPlacement3D m_place;                            // A coordinate system of widget manipulator
    double m_visualSag;                               // Value of sag for visualization
};
