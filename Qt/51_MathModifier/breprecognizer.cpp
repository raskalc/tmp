#include "breprecognizer.h"
#include <action_b_shaper.h>
#include <name_check.h>

#include <last.h>

//-----------------------------------------------------------------------------
// Constructor
// ---
BRepRecognizer::BRepRecognizer(SelectionManagerPtr ptrSelectionManager, 
    SPtr<MbModel> model, QtOpenGLSceneWidget* widget, double visualSag) 
    : m_ptrModel(model)
    , m_ptrSelectionManager(ptrSelectionManager)
    , m_ptrWidget(widget)
    , m_visualSag(visualSag)
{
    // Linking the Body Transform End Signal to the Graphics Window Widget Update Slot
    Object::Connect(this, &BRepRecognizer::BRepRecognizeComplete, m_ptrWidget, &QtOpenGLSceneWidget::updateWidget);
    // Setting the waiting cursor
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
}

//-----------------------------------------------------------------------------
// Destructor
// ---
BRepRecognizer::~BRepRecognizer()
{
    // Removing the link of the Body Transform End Signal to the Graphics Window Widget Update Slot
    Object::Disconnect(this, &BRepRecognizer::BRepRecognizeComplete, m_ptrWidget, &QtOpenGLSceneWidget::updateWidget);
    // Recovering of the cursor
    QApplication::restoreOverrideCursor();
    // Deselecting all objects
    m_ptrSelectionManager->ResetSelect();
}

//-----------------------------------------------------------------------------
// Performing a conversion of a selected mesh object to B-Rep format
// ---
void BRepRecognizer::RecognizeSelectedItems()
{
    // Getting all selected objects
    auto lstItem = m_ptrSelectionManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it) 
        {
        if (InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(*it)) 
        {
            // Obtaining a pointer to the mathematical object of the selected geometry
            MbItem* MathItem = const_cast<MbItem*>(item->GetMathItem());
            if (MathItem->IsA() == st_Mesh) 
            {
                MeshSPtr mesh(static_cast<MbMesh*>(MathItem));
                SolidSPtr solid;
                // Running the conversion process
                if (ProcessMesh(mesh, solid)) 
                {
                    // Replacing the geometric object in a model
                    m_ptrModel->ReplaceItem(*MathItem, *solid);
                    // Creating a new representation of a geometric object
                    MathRepresentation* MathRepr = static_cast<MathRepresentation*>(GeometryFactory::Instance()->CreateMathRep(solid, CommandType::Synchronous));
                    // Getting the scene segment containing the selected object
                    SceneSegment* segment = const_cast<SceneSegment*>(item->GetSceneSegment());
                    if (MathRepr != nullptr && segment != nullptr) 
                    {
                        // Setting a new object representation to a segment
                        segment->SetRepresentation(MathRepr);
                        // Setting the value of the sag during rendering and rebuilding the view
                        MathRepr->SetVisualSag(m_visualSag, true);
                        emit BRepRecognizeComplete();
                    }
                    break;
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Converting the passed MbMesh object to B-Rep format and saving it to MbSolid object
// ---
bool BRepRecognizer::ProcessMesh(MeshSPtr& mesh, SolidSPtr& solid)
{
    if (mesh.is_null())
        return false;

    MbFaceShell* shell = nullptr;
    bool useRelativeTolerance = true;
    bool smoothBoundaryEdges = false;
    double bAngle = 1.5;
    double tolerance = -1;
    MbeSurfReconstructMode surfReconstructMode = srm_All;
    MbMeshProcessorValues params(useRelativeTolerance, smoothBoundaryEdges, tolerance, bAngle, surfReconstructMode);
    // Performing a Mesh to B-Rep Transform
    MbResultType result = ConvertMeshToShell(*mesh, shell, params);

    if (result == rt_Success && shell != nullptr) 
    {
        MbSNameMaker nm(ct_MeshShell);
        MbCreator* creator = nullptr;
        // Create a new MbSolid object using the resulting wrapper
        SolidSPtr pSolid(new MbSolid(shell, creator));
        // Set names for all topological objects of the body (faces, edges, vertices)
        SetItemNames(*pSolid, nm, true);
        solid = pSolid;
        return true;
    }
    return false;
}
