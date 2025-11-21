#include <QApplication>
#include <QtWidgets/QHBoxLayout>

#include <vsn_application.h>
#include <qt_openglwidget.h>
#include <qt_openglwindow.h>
#include <last.h>

static NodeKey createShapeSegment(GeometryRep* pShapeRep, const MbVector3D& vecMove, const Color& color, SceneSegment* pParent)
{
    SceneSegment* pSegment = new SceneSegment(pShapeRep, pParent);
    if (color.IsValid())
        pSegment->SetColorPresentationMaterial(color);
    pSegment->GetTransform().Move(vecMove);
    return pSegment->GetUniqueKey();
}

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("OpenGLWindow");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QWidget widget;
    QtVision::QtOpenGLSceneWindow* view = new QtVision::QtOpenGLSceneWindow();
    QWidget* container = QWidget::createWindowContainer(view);
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    hLayout->addWidget(container, 1);

    Light* pLight = view->graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0, -1.0, -1.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);
    view->viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);

    SceneSegment* pTopSegment = view->sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    // 1 Cone
    ::createShapeSegment(GeometryFactory::Instance()->CreateCone(1.5, 1.5), MbVector3D(0.0, 4.0, -1.5), Color(255, 0, 0), pTopSegment);

    PrCameraOrbit* pProcess = new PrCameraOrbit(view->graphicsScene(), view->graphicsEngine()->GetTopEssence());
    pProcess->SetMouseButtonsActivate({ VSN::mb_RButton });

//    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom | QtVision::pt_Rotate;
//    QtVision::createProcessesCameraControls(this, ptTypes);

    view->viewport()->ZoomToFit(view->sceneContent()->GetBoundingBox());

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
