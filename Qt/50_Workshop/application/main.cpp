#include <QApplication>
#include <QSettings>
#include <QDir>
#include <QStandardPaths>
#include <QMessageBox>
#include <vsn_application.h>
#include <qt_openglwidget.h>

#include "mainwindow.h"

#include <last.h>

using namespace VSN;

int main(int argc, char **argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);

    if (!QtVision::activateLicense())
        return 0;

    QCoreApplication::setApplicationName("Workshop");
    QCoreApplication::setOrganizationName("C3DLabs");
    QCoreApplication::setApplicationVersion("1.0");

    QtVision::initializingTheme(QtVision::FlatDark);
    qGuiApp->setAttribute(Qt::AA_ShareOpenGLContexts);
//    app.setAttribute(Qt::AA_UseHighDpiPixmaps);

    // Должно быть сделано до создания любого класса QSettings.
    QSettings::setDefaultFormat(QSettings::IniFormat);
    qApp->setWindowIcon(QIcon(":/res/crystal.ico"));

    MainWindow window;
    window.showNormal();
    return app.exec();
}
