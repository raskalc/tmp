#include <QApplication>
#include <QBoxLayout>

#include <QPushButton>
#include <QCommandLinkButton>

#include <vsn_application.h>
#include "texture3d.h"
#include "gui.h"

#include <last.h>

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Texture3D Loading");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    Texture3DLoading* textureLoading = new Texture3DLoading();
    textureLoading->setMinimumSize(QSize(200, 100));
    if (!textureLoading->isValid())
    {
        delete textureLoading;
        return 0;
    }
    textureLoading->headToolbar(true);

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(textureLoading, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Texture3D Loading"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision texture3D loading"));
    info->setDescription(QString::fromLatin1("This example shows how load texture 3d."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, textureLoading, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    vLayout->addWidget(info);

    // GUI
    ShaderParamsTuningGUI shaderParamsTuningGUI(vLayout, textureLoading);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
