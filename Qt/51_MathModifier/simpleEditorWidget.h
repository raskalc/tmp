#ifndef __SIMPLE_EDITOR_H
#define __SIMPLE_EDITOR_H

#include <QFile>
#include <qt_openglwidget.h>
#include <scenegenerator.h>
#include <model_entity.h>
#include "directmodeler.h"

using namespace VSN;
using namespace QtVision;

//-----------------------------------------------------------------------------
// The SimpleEditorWidget class is a workspace widget of an example 3D editor
// ---
class SimpleEditorWidget : public QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(SimpleEditorWidget)
public:
    // Constructor
    explicit SimpleEditorWidget();
    // Destructor 
    virtual ~SimpleEditorWidget();
protected:
    // Initializing OpenGL Resources and the Window Client Area
    virtual void initializeGL();
    // Setting the highlighting mode for objects under the cursor with a VSN::ObjectPickSelection object
    void setObjectPickerState(bool state);
    // Loading a file, initializing the m_ptrModel field and starting the creation of a scene display graph
    void loadFile(const QString& files);
    // Finishing the construction of the scene display graph by the SceneGenerator object
    void slotFinishBuildRep();
public Q_SLOTS:
    // Opening a model from a file
    void slotOpenModel();
    // Convert selected mesh to B-Rep
    void slotRecognizeBRep();
    // Deleting a Highlight Face of a Body
    void slotRemoveFace();
    // Applying an indent to a selected face of a body
    void slotDirectModeling();
    // Saving the Model to a File
    void slotSaveModel();
private:
    SPtr<MbModel> m_ptrModel;                              // Geometric model
    std::shared_ptr<SceneGenerator> m_ptrSceneGenerator;   // SceneGenerator, an object that builds a scene display graph
    SelectionManagerPtr m_ptrSelectManager;                // SelectManager, an object that provides selection of geometry elements in the graphics window
    std::unique_ptr<DirectModeler> m_ptrDirectModeler;     // DirectModeler, an object that applies offset to the selected face
    double m_visualSag;                                    // Value of sag for visualization
};

#endif // __SIMPLE_EDITOR_H
