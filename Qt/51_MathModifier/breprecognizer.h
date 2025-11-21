#include <vsn_selectionmanager.h>
#include <qt_openglwidget.h>
#include <model.h>
#include <solid.h>
#include <mesh.h>

using namespace c3d;
using namespace VSN;
using namespace QtVision;

//------------------------------------------------------------------------------
//  An object that performs recognition of the selected mesh
// ---
class BRepRecognizer : public Object
{
    VSN_OBJECT(BRepRecognizer)
public:
    // Constructor
    BRepRecognizer(SelectionManagerPtr ptrSelectionManager, SPtr<MbModel> model, QtOpenGLSceneWidget* widget, double visualSag = Math::visualSag);
    // Destructor
    virtual ~BRepRecognizer();
    // Performing a conversion of a selected mesh object to B-Rep format
    void RecognizeSelectedItems();
private:
    // Converting the passed MbMesh object to B-Rep format and saving it to MbSolid object
    bool ProcessMesh(MeshSPtr& mesh, SolidSPtr& solid);
public:
    // End of conversion to B-Rep signal
    VSN_SIGNAL(Public, BRepRecognizeComplete, void BRepRecognizeComplete())
private:
    SPtr<MbModel> m_ptrModel;                                  // Geometric model
    QtOpenGLSceneWidget* m_ptrWidget;                // Graphics area widget
    SelectionManagerPtr m_ptrSelectionManager;   // SelectManager, an object that provides selection of geometry elements in the graphics window
    double m_visualSag;                                        // Value of sag for visualization
};

