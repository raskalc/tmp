#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QToolButton>
#include <QSplitter>

#include <vsn_inputinstallation.h>
#include <vsn_application.h>
#include <qt_openglwidget.h>
#include "sceneeditor.h"

#include <last.h>

static QSize sizeIcons = QSize(24, 24);

// ---
static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, int strMaxWidth = -1)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
    QWidget* lineEdit = new QDoubleSpinBox();
    labelKey->setBuddy(lineEdit);
    if (strMaxWidth != -1)
        labelKey->setMinimumWidth(strMaxWidth);
    hGroupLayout->addWidget(labelKey);
    hGroupLayout->addWidget(lineEdit);
    if (vGroupLayout)
        vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
}


QToolButton* createToolButton(const QIcon& icon, QLayout* layout)
{
    QToolButton* button = new QToolButton();
    button->setCheckable(false);
    button->setIconSize(QSize(24, 24));
    button->setIcon(icon);
    layout->addWidget(button);
    return button;
}

// ---
static void settingViewport(Viewport* viewport)
{
    viewport->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport->GetCamera()->SetPosition(MbCartPoint3D(0.0, 40.0, 1000.0));
    viewport->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport->GetCamera()->SetPositionTarget(MbCartPoint3D(0.0, 100.0, -1.0));
    viewport->GetCamera()->RotateAboutTarget(MbVector3D::xAxis, -0.5);
}

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);
    /// make a shared context
    QApplication::setAttribute(Qt::AA_ShareOpenGLContexts, true);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Scene Views");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;


    GraphicsSceneEnginePtr ptrEngine = std::make_shared<GraphicsSceneEngine>();
    std::shared_ptr<SceneEditor> pEditor = std::make_shared<SceneEditor>(ptrEngine);
    // Shared OpenGLContextContainer - will be removed automatically
    OpenGLContextContainer* pContextContainer = new OpenGLContextContainer;
    QtVision::QtOpenGLSceneWidget* pSceneView1 = new QtVision::QtOpenGLSceneWidget(ptrEngine, pContextContainer); settingViewport(pSceneView1->viewport());
    QObject::connect(pEditor.get(), SIGNAL(updateScene()), pSceneView1, SLOT(update()));
    QtVision::QtOpenGLSceneWidget* pSceneView2 = new QtVision::QtOpenGLSceneWidget(ptrEngine, pContextContainer); settingViewport(pSceneView2->viewport());
    QObject::connect(pEditor.get(), SIGNAL(updateScene()), pSceneView2, SLOT(update()));
    QtVision::QtOpenGLSceneWidget* pSceneView3 = new QtVision::QtOpenGLSceneWidget(ptrEngine, pContextContainer); settingViewport(pSceneView3->viewport());
    QObject::connect(pEditor.get(), SIGNAL(updateScene()), pSceneView3, SLOT(update()));
    QtVision::QtOpenGLSceneWidget* pSceneView4 = new QtVision::QtOpenGLSceneWidget(ptrEngine, pContextContainer); settingViewport(pSceneView4->viewport());
    QObject::connect(pEditor.get(), SIGNAL(updateScene()), pSceneView4, SLOT(update()));
    QtVision::createProcessesCameraControls(pSceneView1->graphicsEngine());

    pSceneView4->viewport()->SetOrthographicProjection(false);
    pSceneView2->graphicsView()->SetRenderMode(rm_HiddenLinesRemoved);

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);

    auto splitter1 = new QSplitter;
    splitter1->addWidget(pSceneView1);
    splitter1->addWidget(pSceneView2);
    splitter1->setLineWidth(1);

    auto splitter2 = new QSplitter;
    splitter2->addWidget(pSceneView3);
    splitter2->addWidget(pSceneView4);
    splitter2->setLineWidth(1);

    auto splitter3 = new QSplitter(Qt::Vertical);
    splitter3->addWidget(splitter1);
    splitter3->addWidget(splitter2);

    hLayout->addWidget(splitter3, 1);

    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("MultiViews"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision MultiViews"));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pSceneView1, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupExt = new QGroupBox(&widget);
    groupExt->setTitle(QStringLiteral("Parameters Extrusion"));
    QVBoxLayout* rowLayout1 = new QVBoxLayout(groupExt);

    QDoubleSpinBox* editorDepth = (QDoubleSpinBox*)labelEdit(rowLayout1, QObject::tr("Depth"));
    editorDepth->setRange(0.0001, 4000.0);
    editorDepth->setSingleStep(5.0);
    editorDepth->setValue(pEditor->depthValue());
    QObject::connect(editorDepth, SIGNAL(valueChanged(double)), pEditor.get(), SLOT(depthChanged(double)));

    QDoubleSpinBox* editorAngle = (QDoubleSpinBox*)labelEdit(rowLayout1, QObject::tr("Angle"));
    editorAngle->setRange(-180.0, 180.0);
    editorAngle->setSingleStep(5.0);
    editorAngle->setValue(pEditor->angleValue());
    QObject::connect(editorAngle, SIGNAL(valueChanged(double)), pEditor.get(), SLOT(angleChanged(double)));
    QObject::connect(pEditor.get(), SIGNAL(resetAngle(double)), editorAngle, SLOT(setValue(double)));

    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QToolButton* createButton = new QToolButton(&widget);
    createButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
     createButton->setText(QObject::tr("Create"));
     QObject::connect(createButton, SIGNAL(pressed()), pEditor.get(), SLOT(createOperation()));
     hGroupLayout->addWidget(createButton);

    vLayout->addWidget(info);
    vLayout->addWidget(groupExt);
    vLayout->addItem(hGroupLayout);

    QHBoxLayout* rowLayoutMode = new QHBoxLayout();
    QToolButton* dimmedWireframe = createToolButton(QIcon(":res/dimmedWireframe.png"), rowLayoutMode);
    QObject::connect(dimmedWireframe, &QToolButton::released, std::bind(&SceneEditor::changeRenderMode, pEditor.get(), RenderMode::rm_ShadedWithEdges));
    QToolButton* shaded = createToolButton(QIcon(":res/shaded.png"), rowLayoutMode);
    QObject::connect(shaded, &QToolButton::released, std::bind(&SceneEditor::changeRenderMode, pEditor.get(), RenderMode::rm_Shaded));
    QToolButton* wireframe = createToolButton(QIcon(":res/hiddenremoved.png"), rowLayoutMode);
    QObject::connect(wireframe, &QToolButton::released, std::bind(&SceneEditor::changeRenderMode, pEditor.get(), RenderMode::rm_HiddenLinesRemoved));
    vLayout->addLayout(rowLayoutMode);

    QHBoxLayout* rowLayoutOrientation = new QHBoxLayout();
    QToolButton* toLeft = createToolButton(QIcon(":res/view_left_32.png"), rowLayoutOrientation);
    QObject::connect(toLeft, &QToolButton::released, std::bind(&SceneEditor::changeOrientation, pEditor.get(), Orientation::Left));
    QToolButton* toTop = createToolButton(QIcon(":res/view_top_32.png"), rowLayoutOrientation);
    QObject::connect(toTop, &QToolButton::released, std::bind(&SceneEditor::changeOrientation, pEditor.get(), Orientation::Up));
    QToolButton* toFront = createToolButton(QIcon(":res/view_front_32.png"), rowLayoutOrientation);
    QObject::connect(toFront, &QToolButton::released, std::bind(&SceneEditor::changeOrientation, pEditor.get(), Orientation::Front));
    vLayout->addLayout(rowLayoutOrientation);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    pEditor->initializeScene();

    return app.exec();
}
