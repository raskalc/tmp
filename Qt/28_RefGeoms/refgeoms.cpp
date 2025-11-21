#include <qt_openglwidget.h>
#include <qt_aboutscenewidget.h>
#include <last.h>

using namespace VSN;

int main(int argc, char **argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Reference geometry");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QtVision::QtOpenGLSceneWidget glWidget;
    // Render Statistics
    glWidget.setAboutSceneWidget(new QtVision::QtAboutSceneWidget(&glWidget));
    RenderStatistics::SetActivation(true);

    glWidget.mainLight()->SetType(Light::DirectionLight);
    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    MbMatrix3D identyty;
    MbMatrix3D rotation;
    rotation.Move(rotation.GetAxisY() * 20);
    size_t n = 20;
    double angle = 2. * M_PI / (double)n;
    SceneSegmentData* pSegmentData = new SceneSegmentData(GeometryFactory::Instance()->CreateSphere(1.5));
    for (size_t i = 0; i < n; ++i)
    {
        rotation.Rotate(MbAxis3D(identyty.GetOrigin(), identyty.GetAxisZ()), angle);
        SceneSegment* pSceneSeg = new SceneSegment(pSegmentData);
        pSceneSeg->GetTransform().SetMatrix(rotation);
        pTopSegment->AddSegment(pSceneSeg);
    }

    auto lstSegment = pTopSegment->GetChildSegments();
    if (!lstSegment.empty())
    {
        std::set<Material*> set = lstSegment.front()->GetMaterials(); Q_ASSERT(set.size() == 1);
        (*set.begin())->SetDiffuse(Color(90, 0, 90));
    }

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.viewport()->ZoomToFit(glWidget.sceneContent()->GetBoundingBox());

    QtVision::setWindowPosition(glWidget);
    glWidget.show();
    return app.exec();
}

