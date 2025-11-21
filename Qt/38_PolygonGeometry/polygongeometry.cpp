#include <QApplication>
#include <QGridLayout>
#include <QTabWidget>
#include <QMainWindow>
#include <vsn_geomsamples.h>
#include <vsn_labelgeometry.h>
#include <vsn_colorarray.h>
#include <vsn_segmentfeatures.h>
#include <qt_openglwidget.h>
#include <last.h>

using namespace VSN;

static SelectionManagerPtr createSelectionManager(QtVision::QtOpenGLSceneWidget* widget)
{
    SelectionManagerPtr ptrSelectManager;
    ptrSelectManager = std::make_shared<SelectionManager>();

    ptrSelectManager->SetSceneContent(widget->sceneContent());
    ptrSelectManager->SetObjectPickSelection(widget->objectPickSelection());
    ptrSelectManager->SetDynamicHighlighting(true);

    Object::Connect(ptrSelectManager.get(), &SelectionManager::signalStateModified, widget, &QtVision::QtOpenGLWidget::updateWidget);

    return ptrSelectManager;
}

static void createLinesFrameBox(float size, const MbVector3D& vecMove, SceneSegment* pParent)
{
    float s = size * 0.5;
    static const std::vector<Point3DF> face_1 = { {-s,-s,s},  {s,-s,s},  {s,s,s},  {-s,s,s},  {-s,-s,s} };
    static const std::vector<Point3DF> face_2 = { {-s,-s,-s}, {s,-s,-s}, {s,s,-s}, {-s,s,-s}, {-s,-s,-s} };
    static const std::vector<Point3DF> face_3 = { {s,-s,-s}, {s,-s,s}, {s,s,s}, {s,s,-s}, {s,-s,-s} };
    static const std::vector<Point3DF> face_4 = { {-s,-s,-s}, {-s,-s,s}, {-s,s,s}, {-s,s,-s}, {-s,-s,-s} };
    static const std::vector<Point3DF> face_5 = { {-s,s,-s}, {s,s,-s}, {s, s,s}, {-s, s,s}, {-s, s,-s} };
    static const std::vector<Point3DF> face_6 = { {-s,-s,-s}, {s,-s,-s}, {s, -s,s}, {-s, -s,s}, {-s, -s,-s} };

    static const std::vector<Point3DFTexture1D> face_1_t = { {{ -s,-s,s }, 0.0f},  {{ s,-s,s }, 0.25f }, {{ s,s,s }, 0.5f },  {{ -s,s,s }, 0.75f },  {{ -s,-s,s }, 1.0f } };
    static const std::vector<Point3DFTexture1D> face_2_t = { {{ -s,-s,-s }, 0.0f}, {{ s,-s,-s }, 0.25f },{{ s,s,-s }, 0.5f }, {{ -s,s,-s }, 0.75f }, {{ -s,-s,-s }, 1.0f } };
    static const std::vector<Point3DFTexture1D> face_3_t = { {{ s,-s,-s }, 0.0f }, {{ s,-s,s }, 0.25f }, {{ s,s,s }, 0.5f },  {{ s,s,-s }, 0.75f },  {{ s,-s,-s }, 1.0f } };
    static const std::vector<Point3DFTexture1D> face_4_t = { {{ -s,-s,-s }, 0.0f },{{ -s,-s,s }, 0.25f },{{ -s,s,s }, 0.5f }, {{ -s,s,-s }, 0.75f }, {{ -s,-s,-s }, 1.0f } };
    static const std::vector<Point3DFTexture1D> face_5_t = { {{ -s,s,-s }, 0.0f }, {{ s,s,-s }, 0.25f }, {{ s, s,s }, 0.5f }, {{ -s, s,s }, 0.75f }, {{ -s, s,-s }, 1.0f } };
    static const std::vector<Point3DFTexture1D> face_6_t = { {{ -s,-s,-s }, 0.0f },{{ s,-s,-s }, 0.25f },{{ s, -s,s }, 0.5f },{{ -s, -s,s }, 0.75f },{{ -s, -s,-s }, 1.0f } };

    static const std::vector<Point3DF> points = { {-s,s,s}, {-s,-s,s}, {s,-s,s}, {s,s, s}, {-s,s,-s}, {-s,-s,-s}, {s,-s,-s}, {s,s,-s} };
    static const std::vector<uint> indices = { 0,1,1,2,2,3,3,0,0,4,1,5,2,6,3,7,4,5,5,6,6,7,7,4 };

    PolygonRep* geomRep = new PolygonRep();
#if 0
    geomRep->AddLine(face_1);
    geomRep->AddLine(face_2);
    geomRep->AddLine({ -s,-s,-s }, { -s,-s,s });
    geomRep->AddLine({ s,-s,-s },  { s,-s,s });
    geomRep->AddLine({ s,s,-s },   { s,s,s });
    geomRep->AddLine({ -s,s,-s },  { -s,s,s });
#endif
    geomRep->AddIndicesPolygon(points.data(), points.size(), indices.data(), indices.size(), {}, 1.0f, 0);

    static ColorsArray colors = { Color(200, 0, 0), Color(200, 100, 0), Color(150, 150, 0), Color(100, 200, 0),
                                  Color(0, 200, 0), Color(0, 200, 100), Color(0, 150, 150), Color(0, 100, 200), Color(0, 0, 200)};
    Pen texturedPen(1.0f, colors, PenStyle::dashedFat);

    geomRep->AddPolygons({
        {face_1.data(), face_6.size(),{1.0}},
        {face_2.data(), face_6.size(),{1.0}},
        {face_1_t.data(),face_1_t.size(),texturedPen, Vector3DF(0,  0,  1) ,1},
        {face_2_t.data(),face_2_t.size(),texturedPen, Vector3DF(0,  0, -1) ,1},
        {face_3_t.data(),face_3_t.size(),texturedPen, Vector3DF( 1, 0, 0)  ,1},
        {face_4_t.data(),face_4_t.size(),texturedPen, Vector3DF(-1, 0, 0)  ,1},
        {face_5_t.data(),face_5_t.size(),texturedPen, Vector3DF(0,  1, 0)  ,1},
        {face_6_t.data(),face_6_t.size(),texturedPen, Vector3DF(0, -1, 0)  ,1},
        });

    geomRep->ArrangeGeometry();
    auto pSegment = new SceneSegment(geomRep, pParent);
    pSegment->GetTransform().Move(vecMove);

    pSegment->AddFeature(new Features::FaceCulling(true));
}

static void InitExample1(QtVision::QtOpenGLSceneWidget& glWidget, QTabWidget& tabWidget)
{
    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.viewport()->SetBackgroundColour(Color(74, 74, 74));

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    int n2 = 4; float size = 50.0f;
    for( int x = -n2; x < n2; ++x)
    { 
        for (int y = -n2; y < n2; ++y)
        {
            for (int z = -n2; z < n2; ++z)
                createLinesFrameBox(size, { x*(size*1.7f),y*(size*1.7f) ,z*(size*1.7f) }, pTopSegment);
        }
    }

    createLinesFrameBox(50.0f, {}, pTopSegment);

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.ZoomToFit();

    tabWidget.addTab(&glWidget, "Example 1");
}

static void InitExample2(QtVision::QtOpenGLSceneWidget& glWidget, QTabWidget& tabWidget)
{
    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.viewport()->SetBackgroundColour(Color(74, 74, 74));

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    pTopSegment = glWidget.sceneContent()->GetRootSegment();
    createLinesFrameBox(50.0f, {}, pTopSegment);

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.ZoomToFit();

    tabWidget.addTab(&glWidget, "Example 2");
}

static void InitExampleSelection(QtVision::QtOpenGLSceneWidget& glWidget, QTabWidget& tabWidget)
{
    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.viewport()->SetBackgroundColour(Color(235, 235, 235));

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    pTopSegment = glWidget.sceneContent()->GetRootSegment();

    PolygonRep* geomRep = new PolygonRep();
    std::vector<Point3DF> points;
    const float lineWidth = 15.0f;
    const int ringPoints = 100;
    const float pi = static_cast<float>(M_PI);
    const float R = 120.0f;
    const float cx = 236.0f;
    const float cy = 248.0f;
    for (int i = 0; i < ringPoints; i++)
    {
        const float a = pi * 2.0f * i / (ringPoints - 1);
        const float x = cx + std::cos(a) * R;
        const float y = cy + std::sin(a) * R;
        points.push_back({x, y, 0.0f});
    }

    geomRep->AddPolygon({points.data(), points.size(), Pen(Color(135, 115, 15), lineWidth)});

    struct Line
    {
        std::vector<PointF> points;
        Color color;
    };

    Line lines[] = {
        {{{444.0f, 360.0f}, {350.0f, 290.0f}, {280.0f, 290.0f}, {180.0f, 200.0f}, {116.0f, 273.0f}}, Color(100, 120, 195)},
        {{{356.0f, 281.0f}, {391.0f, 241.0f}, {391.0f, 90.0f}}, Color(55, 165, 85)},
        {{{288.0f, 191.0f}, {341.0f, 191.0f}, {433.0f, 277.0f}}, Color(245, 245, 45)},
        {{{431.0f, 88.0f}, {254.0f, 290.0f}, {177.0f, 290.0f}, {59.0f, 425.0f}}, Color(160, 95, 175)},
        {{{80.0f, 11.0f}, {288.0f, 192.0f}, {288.0f, 491.0f}}, Color(235, 170, 65)},
        {{{58.0f, 119.0f}, {435.0f, 446.0f}}, Color(225, 130, 20)},
        {{{173.0f, 230.0f}, {59.0f, 356.0f}}, Color(50, 190, 225)},
        {{{305.0f, 11.0f}, {305.0f, 150.0f}, {177.0f, 291.0f}, {177.0f, 491.0f}}, Color(95, 195, 35)},
        {{{261.0f, 10.0f}, {261.0f, 130.0f}, {178.0f, 223.0f}, {178.0f, 291.0f}, {199.0f, 310.0f}, {199, 491}}, Color(150, 150, 150)},
        {{{305.0f, 86.0f}, {261.0f, 49.0f}}, Color(95, 195, 35)},
        };

    for (const auto& line : lines)
    {
        points.clear();
        for (const auto& point : line.points)
            points.push_back({point.GetX(), point.GetY(), 0.0f});

        geomRep->AddPolygon({points.data(), points.size(), Pen(line.color, lineWidth), 1});
    }
    geomRep->ArrangeGeometry();
    new SceneSegment(geomRep, pTopSegment);

    QtVision::createProcessesCameraControls(glWidget.graphicsEngine(), QtVision::ProcessType::pt_Pan | QtVision::ProcessType::pt_Zoom);
    glWidget.ZoomToFit();

    tabWidget.addTab(&glWidget, "Selection");
}

int main(int argc, char **argv) 
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Polygon Geometry");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QMainWindow mainWindow;

    QWidget* centralwidget = new QWidget(&mainWindow);
    QGridLayout* gridLayout = new QGridLayout(centralwidget);
    gridLayout->setSpacing(0);
    gridLayout->setContentsMargins(0, 0, 0, 0);
    QTabWidget* tabWidget = new QTabWidget(centralwidget);
    tabWidget->setTabPosition(QTabWidget::North);

    GraphicsSceneEnginePtr ptrEngine = std::make_shared<GraphicsSceneEngine>();
    OpenGLContextContainer* pContextContainer = new OpenGLContextContainer;

    QtVision::QtOpenGLSceneWidget glWidget(ptrEngine, pContextContainer);
    glWidget.graphicsView()->GetOrientationMarker()->SetEnabled(false);
    InitExample1(glWidget, *tabWidget);

    QtVision::QtOpenGLSceneWidget glWidget2;
    InitExample2(glWidget2, *tabWidget);

    QtVision::QtOpenGLSceneWidget glWidget3;
    InitExampleSelection(glWidget3, *tabWidget);
    SelectionManagerPtr selection = createSelectionManager(&glWidget3);

    gridLayout->addWidget(tabWidget, 0, 0, 1, 1);
    mainWindow.setCentralWidget(centralwidget);
    QtVision::setWindowPosition(mainWindow);

    mainWindow.show();
    tabWidget->setCurrentIndex(1);
    tabWidget->setCurrentIndex(0);
    return app.exec();
}
