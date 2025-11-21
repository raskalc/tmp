#include <QFormLayout>

#include "scene.h"
#include <last.h>

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Fonts");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QWidget widget;
    FontsScene* pSceneWidget = new FontsScene();
    LabelGeometry* pTextGeometry = pSceneWidget->createTextGeometry(WString("The quick brown fox\njumps over the lazy dog"));
    VSN_UNUSED(pTextGeometry);
    Properties* properties = new Properties(pSceneWidget, &widget);
    QObject::connect(properties, SIGNAL(fontChanged(const Font&)), pSceneWidget, SLOT(setFont(const Font&)));
    properties->initControls();

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QLayout* propertiesLayout = properties->getLayout();
    propertiesLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pSceneWidget, 1);
    hLayout->addLayout(propertiesLayout);
    widget.setWindowTitle(QStringLiteral("Fonts"));

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
