#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QCommandLinkButton>

#include <vsn_application.h>
#include <qt_openglwidget.h>
#include "facematerials.h"
#include <last.h>

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);

    Math::SetMultithreadedMode(mtm_Off);

    if (!QtVision::activateLicense())
        return 0;

    app.setApplicationName("Face Materials");
    app.setOrganizationName("C3DLabs");

    FaceMaterialsWidget* materialWidget = new FaceMaterialsWidget();
    materialWidget->setMinimumSize(QSize(200, 100));
    materialWidget->headToolbar(true);

    if (!materialWidget->isValid())
    {
        delete materialWidget;
        return 0;
    }

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(materialWidget, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Face Materials"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision face materials"));
    info->setDescription(QString::fromLatin1("You can modify options to change material of object."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, materialWidget, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupVis = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayout = new QVBoxLayout(groupVis);
    groupVis->setTitle(QStringLiteral("Vision primitive"));
    PropertiesView* properties = new PropertiesView(materialWidget);
    QObject::connect(materialWidget, &FaceMaterialsWidget::enabledChanged, properties, &PropertiesView::setEnabled);
    QObject::connect(materialWidget, &FaceMaterialsWidget::selectionChanged, properties, &PropertiesView::selectionChanged);
    QObject::connect(properties, &PropertiesView::applyMaterial, materialWidget, &FaceMaterialsWidget::applyMaterial);
    vGroupLayout->addWidget(properties);
    vLayout->addWidget(info);
    vLayout->addWidget(groupVis);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
