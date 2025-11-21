#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QAction>
#include <QToolButton>
#include <QLabel>
#include <QLineEdit>
#include <QFormLayout>
#include <QMainWindow>
#include <QDockWidget>
#include <QTableWidget>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QCommandLinkButton>
#include <vsn_application.h>
#include "simpleEditorWidget.h"

#include <last.h>

//------------------------------------------------------------------------------
// Creating a button by passed parameters
// ---
QToolButton* createToolButton(const QIcon& icon, QLayout* layout, QSize size, bool checkable, QString toolTip)
{
    QToolButton* button = new QToolButton();
    button->setCheckable(checkable);
    button->setIconSize(size);
    button->setIcon(icon);
    button->setToolTip(toolTip);
    layout->addWidget(button);
    return button;
}

//------------------------------------------------------------------------------
// Create a button group
// ---
QGroupBox* createActionGroup(QWidget* widget, SimpleEditorWidget* eventReceiver)
{
    QGroupBox* groupActions = new QGroupBox(widget);
    QFormLayout* actionLayout = new QFormLayout(groupActions);
    actionLayout->setMargin(2);
    actionLayout->setSpacing(2);
    QVBoxLayout* fGroupLayout = new QVBoxLayout();
    fGroupLayout->setAlignment(Qt::AlignVCenter);

    // Creating buttons and binding release signal to the slots
    QObject::connect(createToolButton(QIcon(":/res/open.svg"), fGroupLayout, QSize(40, 40), false, "Open model")
        , &QToolButton::released, eventReceiver, &SimpleEditorWidget::slotOpenModel);
    QObject::connect(createToolButton(QIcon(":/res/recognize.svg"), fGroupLayout, QSize(40, 40), false, "Recognize B-Rep")
        , &QToolButton::released, eventReceiver, &SimpleEditorWidget::slotRecognizeBRep);
    QObject::connect(createToolButton(QIcon(":/res/delete.svg"), fGroupLayout, QSize(40, 40), false, "Remove Face")
        , &QToolButton::released, eventReceiver, &SimpleEditorWidget::slotRemoveFace);
    QObject::connect(createToolButton(QIcon(":/res/direct.svg"), fGroupLayout, QSize(40, 40), false, "Direct modeling")
        , &QToolButton::released, eventReceiver, &SimpleEditorWidget::slotDirectModeling);
    QObject::connect(createToolButton(QIcon(":/res/save.svg"), fGroupLayout, QSize(40, 40), false, "Save")
        , &QToolButton::released, eventReceiver, &SimpleEditorWidget::slotSaveModel);

    actionLayout->addRow(fGroupLayout);
    return groupActions;
}


// ---
int main(int argc, char** argv)
{
    Math::SetMultithreadedMode(mtm_Off);

    // Creating the C3D Vision Application object
    Application vapp;
    // Creating the Qt Application object
    QApplication app(argc, argv);

    // Obtaining a license for C3D Toolkit components
    if (!QtVision::activateLicense())
        return 0;

    // Creating a workspace widget of the model editor
    SimpleEditorWidget* pSimpleEditorWidget = new SimpleEditorWidget();
    pSimpleEditorWidget->setMinimumSize(QSize(200, 100));
    // Creating a view changing buttons bar
    pSimpleEditorWidget->headToolbar();

    // Main application window
    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QStringLiteral("MathModifier"));
    mainWindow.setWindowIcon(QIcon(":/res/titleIcon.ico"));

    QWidget* widget = new QWidget();
    mainWindow.setCentralWidget(widget);

    QHBoxLayout* hLayout = new QHBoxLayout(widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    // Adding the workspace widget to the main window
    hLayout->addWidget(pSimpleEditorWidget, 1);
    hLayout->addLayout(vLayout);
    // Creating an action buttons bar
    vLayout->addWidget(createActionGroup(widget, pSimpleEditorWidget));

    // Positioning the main window
    QtVision::setWindowPosition(mainWindow);
    // Showing the window
    mainWindow.show();
    // Starting a message loop
    return app.exec();
}
