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
// An object that removes the selected face
// ---
class FaceRemover : public Object
{
    VSN_OBJECT(FaceRemover)
public:
    // Constructor
    FaceRemover(SelectionManagerPtr ptrSelectionManager, SPtr<MbModel> model, 
        QtOpenGLSceneWidget* widget, double visualSag);
    // Destructor
    virtual ~FaceRemover();
    // Performing deletion of faces selected in the graphics window
    void RemoveSelectedFace();
private:
    // Performing face removal in MbSolid object
    bool ProcessRemoveFaces(RPArray<MbFace>& faces, SolidSPtr& solid, SolidSPtr& outSolid);
public:
    // Signal for the end of the face removal process
    VSN_SIGNAL(Public, FaceRemovingComplete, void FaceRemovingComplete())
private:
    SPtr<MbModel> m_ptrModel;                     // Geometric model
    SelectionManagerPtr m_ptrSelectionManager;    // SelectManager, an object that provides selection of geometry elements in the graphics window
    QtOpenGLSceneWidget* m_ptrWidget;             // Graphics area widget
    SceneSegment* m_ptrSegment;                   // The segment of the scene in which the processed body is located
    MathRepresentation* m_ptrRepresentation;      // MathRepresentation, an object of representation of the processed body
    double m_visualSag;                           // Value of sag for visualization
};
