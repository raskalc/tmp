#include <qt_openglwidget.h>
#include <QMouseEvent>
#include <vsn_texture2d.h>
#include <qt_resstream.h>
#include <vsn_patternmaterial.h>
#include <last.h>

using namespace VSN;

/**/
static SceneSegment* createShapeSegment(GeometryRep* pShapeRep, const MbVector3D& vecMove,
    const Image& image, SceneSegment* pParent)
{
    SceneSegment* pSegment = new SceneSegment(pShapeRep, pParent);
    std::set<Material*> setMaterial = pSegment->GetMaterials();
    Texture2D* pTexture2D = new Texture2D(image);
    pTexture2D->SetFilters(TextureFilter::Linear, TextureFilter::Linear);
    (*setMaterial.begin())->SetTexture(pTexture2D);
    pSegment->GetTransform().Move(vecMove);
    return pSegment;
}


/**/
int main(int argc, char **argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Texture2d");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QtVision::QtOpenGLSceneWidget glWidget;
    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    QtVision::QtResStream scuare(":/res/scuare.png");
    QtVision::QtResStream cube1(":/res/scuare.png");
    QtVision::QtResStream cube2(":/res/scuare.png");

    // 1 Rectangle
    ::createShapeSegment(GeometryFactory::Instance()->CreateRectangle(700.0, 700.0),
        MbVector3D(0.0, 0.0, 0.0), scuare, pTopSegment);
    // 1 Box
    ::createShapeSegment(GeometryFactory::Instance()->CreateBox(200.0, 200.0, 200.0),
        MbVector3D(-170.0, 0.0, 250), cube1, pTopSegment);
    // 2 Box
    BoxRep* pPatternBox = GeometryFactory::Instance()->CreateBox(200.0, 200.0, 200.0);
    PatternMaterial* patternMaterial = new PatternMaterial();
    pPatternBox->GetGeomList().first()->ReplaceMainMaterial(patternMaterial);
    ::createShapeSegment(pPatternBox, MbVector3D(170.0, 0.0, 250), cube2, pTopSegment);

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.viewport()->ZoomToFit(glWidget.sceneContent()->GetBoundingBox());

    QtVision::setWindowPosition(glWidget);
    glWidget.show();
    return app.exec();
}
