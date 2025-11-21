#include "triadgeometry.h"
#include <last.h>

using namespace VSN;

/**/
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("TriadGeometry");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QWidget mainWindow;
    mainWindow.setWindowTitle(QStringLiteral("TriadGeometry"));

    QHBoxLayout* hLayout = new QHBoxLayout(&mainWindow);
    TriadGeometryWidget* triadGeometryWidget = new TriadGeometryWidget;
    hLayout->addWidget(triadGeometryWidget, 1);
    TriadControls* triadControls = new TriadControls(*triadGeometryWidget->getTriad());
    hLayout->addLayout(triadControls);
    QObject::connect(triadControls, SIGNAL(triadChanged()), triadGeometryWidget, SLOT(update()));

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    return app.exec();
}
