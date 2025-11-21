#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QRadioButton>
#include <QGroupBox>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QCheckBox>

#include <vsn_application.h>
#include "usercameraprocess.h"
#include <last.h>

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Custom Process");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    CustomProcessView* pProcessView = new CustomProcessView();
    pProcessView->setMinimumSize(QSize(200, 100));

    QWidget widget;

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pProcessView, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Custom process"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision Custom process"));
    info->setDescription(QString::fromLatin1("This example shows how to create a scene management process on your own."));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pProcessView, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupPixelCulling = new QGroupBox();
    QVBoxLayout* vGroupLayout = new QVBoxLayout(groupPixelCulling);
    groupPixelCulling->setTitle(QString("Rotation type"));

    QRadioButton* rotateAxisUpVector = new QRadioButton("rotate around axis &UpVector");
    rotateAxisUpVector->setObjectName("rotateAroundAxisUpVector");
    QObject::connect(rotateAxisUpVector, &QRadioButton::toggled, pProcessView, &CustomProcessView::slotSwitchRotateType);
    rotateAxisUpVector->setChecked(true);

    vGroupLayout->addWidget(rotateAxisUpVector);
    QRadioButton* rotateAxisX = new QRadioButton("rotate around axis &X");
    rotateAxisX->setObjectName("rotateAroundAxisX");
    QObject::connect(rotateAxisX, &QRadioButton::toggled, pProcessView, &CustomProcessView::slotSwitchRotateType);
    vGroupLayout->addWidget(rotateAxisX);
    QRadioButton* rotateAxisY = new QRadioButton("rotate around axis &Y");
    rotateAxisY->setObjectName("rotateAroundAxisY");
    QObject::connect(rotateAxisY, &QRadioButton::toggled, pProcessView, &CustomProcessView::slotSwitchRotateType);
    vGroupLayout->addWidget(rotateAxisY);
    QRadioButton* rotateAxisZ = new QRadioButton("rotate around axis &Z");
    rotateAxisZ->setObjectName("rotateAroundAxisZ");
    QObject::connect(rotateAxisZ, &QRadioButton::toggled, pProcessView, &CustomProcessView::slotSwitchRotateType);
    vGroupLayout->addWidget(rotateAxisZ);

    vLayout->addWidget(info);
    vLayout->addWidget(groupPixelCulling);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
