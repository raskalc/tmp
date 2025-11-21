#include <mesh.h>
#include "gWindow.h"
#include <qt_openglwidget.h>
#include <vsn_vision.h>
#include <last.h>
#include <QDebug>
#include <QShortcut>
#include <QStackedWidget>
#include "sk.h"
using namespace VSN;

void setupShortcut(QStackedWidget* stackedWidget, int index1, int index2) {
    QShortcut* shortcut = new QShortcut(QKeySequence(Qt::Key_Insert), stackedWidget);
    QObject::connect(shortcut, &QShortcut::activated, [stackedWidget, index1, index2]() {
        int current = stackedWidget->currentIndex();
        qDebug() << "Insert key pressed. Current index:" << current;
        if (current == index1) {
            stackedWidget->setCurrentIndex(index2);
        } else {
            stackedWidget->setCurrentIndex(index1);
        }
    });
}

int main(int argc, char** argv) {
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("MathGeoms");
    app.setOrganizationName("C3DLabs");
    if (!QtVision::activateLicense())
        return 0;
    g_window wnd;
    Sketch sk;
    QStackedWidget* stackedWidget = new QStackedWidget();

    auto page1 = wnd.Create();                                // page1 owns the widget
    
    // Callback функция: при нажатии "To 3D" переносим контур и меняем страницу
    auto onTo3D = [&wnd, stackedWidget](MbContour* contour) {
        wnd.AddSketch(contour);
        stackedWidget->setCurrentIndex(0); // Возвращаемся на 3D вид
    };

    auto page2 = sk.CreateSketch(onTo3D);                     // page2 owns the widget
    
    int index1 = stackedWidget->addWidget(page1.release());   // index1 = 0
    int index2 = stackedWidget->addWidget(page2.release());   // index2 = 1
    setupShortcut(stackedWidget, index1, index2);

    stackedWidget->show();
    return app.exec();
}
