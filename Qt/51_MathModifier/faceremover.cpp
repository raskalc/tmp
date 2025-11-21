#include "faceremover.h"
#include <solid.h>
#include <action_direct.h>

#include <last.h>

//-----------------------------------------------------------------------------
// Constructor
// ---
FaceRemover::FaceRemover(SelectionManagerPtr ptrSelectionManager, SPtr<MbModel> model,
    QtOpenGLSceneWidget* widget, double visualSag = Math::visualSag)
    : m_ptrModel(model)
    , m_ptrWidget(widget)
    , m_ptrSegment(nullptr)
    , m_ptrRepresentation(nullptr)
    , m_ptrSelectionManager(ptrSelectionManager)
    , m_visualSag(visualSag)
{
    // Linking the Body Transform End Signal to the Graphics Window Widget Update Slot
    Object::Connect(this, &FaceRemover::FaceRemovingComplete, m_ptrWidget, &QtOpenGLSceneWidget::updateWidget);
    // Setting the waiting cursor
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
}

//-----------------------------------------------------------------------------
// Destructor
// ---
FaceRemover::~FaceRemover()
{
    // Removing the link of the Body Transform End Signal to the Graphics Window Widget Update Slot
    Object::Disconnect(this, &FaceRemover::FaceRemovingComplete, m_ptrWidget, &QtOpenGLSceneWidget::updateWidget);
    // Recovering of the cursor
    QApplication::restoreOverrideCursor();
    // Deselecting all objects
    m_ptrSelectionManager->ResetSelect();
}

//-----------------------------------------------------------------------------
// Performing deletion of faces selected in the graphics window
// ---
void FaceRemover::RemoveSelectedFace()
{
    // Getting all selected objects
    RPArray<MbFace> faces;
    SolidSPtr initialSolid;
    SceneSegment* segment = nullptr;
    auto lstItem = m_ptrSelectionManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        if (InstSelectionItem* item = static_cast<InstSelectionItem*>(*it))
        {
            // Getting the scene segment containing the selected object
            segment = const_cast<SceneSegment*>(item->GetSceneSegment());
            // Obtaining a pointer to the mathematical object of the selected geometry
            MbItem* pMathItem = const_cast<MbItem*>(item->GetMathItem());
            if (pMathItem != nullptr)
            {
                if (pMathItem->IsA() == st_Solid)
                {
                    MbSolid* pSolid = const_cast<MbSolid*>(static_cast<const MbSolid*>(pMathItem));
                    // Check that all selected faces belong to the same body
                    if (initialSolid == nullptr)
                        initialSolid = pSolid;
                    else if (initialSolid != pSolid) 
                        break;
                    uint32 id = item->GetMathPrimitive();
                    if (id != UNDEFINED_SNAME) 
                    {
                        // Get a pointer to the selected face
                        const MbFace* face = pSolid->FindFaceByHash(id);
                        if (face != nullptr)
                            faces.Add(const_cast<MbFace*>(face));
                    }
                }
            }
        }
    }
    ::AddRefItems(faces);
    SolidSPtr result;
    // Performing an deleting
    if (ProcessRemoveFaces(faces, initialSolid, result))
    {
        // Replacing a geometric object in a model
        m_ptrModel->ReplaceItem(*initialSolid, *result);
        // Getting the representation of object
        MathRepresentation* mathRepresentation = vobject_cast<MathRepresentation*>(segment->GetRepresentation());
        VSN_ASSERT(mathRepresentation != nullptr);
        if (mathRepresentation != nullptr)
        {
            mathRepresentation->SetBuildType(CommandType::Synchronous);
            // Setting a new geometric object to the representation and setting necessary value of the visual sag
            mathRepresentation->SetMathItem(result, m_visualSag);
        }
    }
    ::ReleaseItems(faces);
    emit FaceRemovingComplete();
}

//-----------------------------------------------------------------------------
// Performing face removal in MbSolid object
// ---
bool FaceRemover::ProcessRemoveFaces(RPArray<MbFace>& faces, SolidSPtr& solid, SolidSPtr& outSolid)
{
    if (faces.size() <= 0 || solid == nullptr)
        return false;
    MbSolid* resultSolid(nullptr);
    ModifyValues parameterModifier;
    parameterModifier.way = dmt_Remove;
    MbSNameMaker names(ct_FaceModifiedSolid, MbSNameMaker::i_SideNone, 0);
    // Performing deletion of faces from a body
    MbResultType opResult = FaceModifiedSolid(*solid, cm_Copy, parameterModifier, faces, names, resultSolid);
    if (opResult == rt_Success)
    {
        outSolid = SolidSPtr(resultSolid);
        return true;
    }
    return false;
}
