#include <mfc_exampleview.h>
#include <mfc_scenerenderer.h>
#include <last.h>

namespace VSN {

namespace MfcVision {

BEGIN_MESSAGE_MAP(ExampleView, COpenGLWnd)
END_MESSAGE_MAP()

ExampleView::ExampleView()
    : COpenGLWnd()
{
    MfcVision::CreateProcessesCameraControls(GetSceneRenderer());
}

//-----------------------------------------------------------------------------
//
// ---
ExampleView::~ExampleView()
{
}

//-----------------------------------------------------------------------------
//
// ---
void ExampleView::InitializeOpenGL()
{
    GetViewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    GetViewport()->SetBackgroundColour(VSN::Color(0xFF, 0xFF, 0xFF));
    GetViewport()->ZoomToFit(GetSceneContent()->GetBoundingBox());
}


} // namespace MfcVision
} // namespace VSN