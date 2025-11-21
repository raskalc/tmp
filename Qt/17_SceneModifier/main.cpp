#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QToolButton>

#include <vsn_application.h>
#include "scenemodifier.h"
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


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Scene Modifier");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    SceneModifier* pSceneModifier = new SceneModifier();
    pSceneModifier->setMinimumSize(QSize(200, 100));

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pSceneModifier, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Scene Modifier"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision SceneModifier"));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pSceneModifier, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupExt = new QGroupBox(&widget);
    groupExt->setTitle(QStringLiteral("Parameters Extrusion"));
    QVBoxLayout* rowLayout1 = new QVBoxLayout(groupExt);

    QDoubleSpinBox* editorDepth = (QDoubleSpinBox*)labelEdit(rowLayout1, QObject::tr("Depth"));
    editorDepth->setRange(0.0001, 4000.0);
    editorDepth->setSingleStep(5.0);
    editorDepth->setValue(pSceneModifier->depthExtrusion());
    QObject::connect(editorDepth, SIGNAL(valueChanged(double)), pSceneModifier, SLOT(depthChanged(double)));

    QDoubleSpinBox* editorAngle = (QDoubleSpinBox*)labelEdit(rowLayout1, QObject::tr("Angle"));
    editorAngle->setRange(-180.0, 180.0);
    editorAngle->setSingleStep(5.0);
    editorAngle->setValue(pSceneModifier->angleExtrusion());
    QObject::connect(editorAngle, SIGNAL(valueChanged(double)), pSceneModifier, SLOT(angleChanged(double)));
    QObject::connect(pSceneModifier, SIGNAL(setValue(double)), editorAngle, SLOT(setValue(double)));

    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QToolButton* createButton = new QToolButton(&widget);
    createButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    createButton->setText(QObject::tr("Create"));
    QObject::connect(createButton, SIGNAL(pressed()), pSceneModifier, SLOT(createOperation()));
    hGroupLayout->addWidget(createButton);

    vLayout->addWidget(info);
    vLayout->addWidget(groupExt);
    vLayout->addItem(hGroupLayout);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
