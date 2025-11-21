#include <QApplication>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QCheckBox>

#include <vsn_application.h>
#include "pixelculling.h"
#include <last.h>

static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, bool doubleEdit, int strMaxWidth)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
    QWidget* lineEdit = nullptr;
    if (doubleEdit)
        lineEdit = new QDoubleSpinBox();
    else
        lineEdit = new QSpinBox();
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
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Pixel Culling");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    PixelCulling* pPixelCulling = new PixelCulling();
    pPixelCulling->setMinimumSize(QSize(200, 100));

    QWidget widget;

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pPixelCulling, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Pixel Culling"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision PixelCulling"));
    info->setDescription(QString::fromLatin1("This example shows that objects can automatically hidden when their size becomes smaller the specified size."));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, pPixelCulling, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupPixelCulling = new QGroupBox();
    QVBoxLayout* vGroupLayout = new QVBoxLayout(groupPixelCulling);
    groupPixelCulling->setTitle(QString("pixel culling"));
    groupPixelCulling->setCheckable(true);
    groupPixelCulling->setChecked(GlobalFlags::IsPixelCullingEnabled());

    QSpinBox* edPxSize = (QSpinBox*)labelEdit(vGroupLayout, QString("Minimum object size"), false, -1);
    edPxSize->setSuffix(QString("px"));
    edPxSize->setRange(0, 100);
    edPxSize->setSingleStep(5);
    QObject::connect(edPxSize, SIGNAL(valueChanged(int)), pPixelCulling, SLOT(slotMinimumObjectSizeChanged(int)));
    QObject::connect(groupPixelCulling, SIGNAL(toggled(bool)), pPixelCulling, SLOT(slotEnablePixelCullingChanged(bool)));
    QObject::connect(pPixelCulling, SIGNAL(valueSizeChanged(int)), edPxSize, SLOT(setValue(int)));

    QCheckBox* checkOrientedBoundBox = new QCheckBox("oriented BoundBox");
    vGroupLayout->addWidget(checkOrientedBoundBox);
    QObject::connect(checkOrientedBoundBox, SIGNAL(stateChanged(int)), pPixelCulling, SLOT(slotOrientedBoundBoxChanged(int)));

    vLayout->addWidget(info);
    vLayout->addWidget(groupPixelCulling);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
