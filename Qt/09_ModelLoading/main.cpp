#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QProgressBar>
#include <QCommandLinkButton>
#include <QFormLayout>
#include <QToolButton>
#include <QButtonGroup>

#include <vsn_application.h>
#include "modelloading.h"
#include <last.h>

// ---
static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, bool doubleEdit, bool readOnly, int strMaxWidth)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
    QWidget* lineEdit = nullptr;
    if (doubleEdit)
        lineEdit = new QDoubleSpinBox();
    else
    {
        lineEdit = new QLineEdit();
        ((QLineEdit*)lineEdit)->setReadOnly(readOnly);
    }
    labelKey->setBuddy(lineEdit);
    if (strMaxWidth != -1)
        labelKey->setMinimumWidth(strMaxWidth);
    hGroupLayout->addWidget(labelKey);
    hGroupLayout->addWidget(lineEdit);
    if (vGroupLayout)
        vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
}

QToolButton* createToolButton(const QIcon& icon, QLayout* layout, bool checkable = true, const char* nameProp = nullptr, int value = 0)
{
    QToolButton* button = new QToolButton();
    button->setCheckable(checkable);
    button->setIconSize(QSize(24, 24));
    button->setIcon(icon);
    if (nameProp)
        button->setProperty(nameProp, QVariant(value));
    layout->addWidget(button);
    return button;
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
    app.setApplicationName("Model Loading");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

//    QtVision::initializingTheme(QtVision::FlatDark);
    ModelLoading* modelLoading = new ModelLoading();
    modelLoading->setMinimumSize(QSize(200, 100));
    if (!modelLoading->isValid())
    {
        delete modelLoading;
        return 0;
    }
    modelLoading->headToolbar(true);

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(modelLoading, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Model Loading"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision model loading"));
    info->setDescription(QString::fromLatin1("This example shows how load c3d model."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, modelLoading, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupVis = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayout = new QVBoxLayout(groupVis);
    groupVis->setTitle(QStringLiteral("Mesh regeneration"));
    QFontMetrics fm(groupVis->font());
    const int strMaxWidth = -1;
    QDoubleSpinBox* editAccuracy = (QDoubleSpinBox*)labelEdit(vGroupLayout, QStringLiteral("Rendering accuracy:"), true, false, strMaxWidth);
    editAccuracy->setValue(Math::visualSag);
    editAccuracy->setDecimals(3);
    editAccuracy->setRange(0.002, 4.0);
    editAccuracy->setSingleStep(0.05);
    QObject::connect(editAccuracy, SIGNAL(valueChanged(double)), modelLoading, SLOT(accuracyChanged(double)));
    QObject::connect(modelLoading, SIGNAL(buildMesh(bool)),      editAccuracy, SLOT(setEnabled(bool)));

    QProgressBar* progressBar = new QProgressBar();
    progressBar->setMaximumHeight(3);
    progressBar->setTextVisible(false);
    QObject::connect(modelLoading, SIGNAL(progressBuild(int)), progressBar, SLOT(setValue(int)));
    QObject::connect(modelLoading, SIGNAL(setRange(int, int)), progressBar, SLOT(setRange(int, int)));
    QObject::connect(modelLoading, SIGNAL(setVisibleBar(bool)), progressBar, SLOT(setVisible(bool)));
    QObject::connect(modelLoading, SIGNAL(resetBar()), progressBar, SLOT(reset()));
    vGroupLayout->addWidget(progressBar);
    progressBar->hide();

    // Orientation
    QGroupBox* groupOrientation = new QGroupBox(&widget);
    groupOrientation->setTitle(QStringLiteral("Orientation"));
    QFormLayout* orientationLayout = new QFormLayout(groupOrientation);
    orientationLayout->setContentsMargins(6, 6, 6, 6); // setMargin(6);
    orientationLayout->setSpacing(6);

    QGroupBox* groupSmooth = new QGroupBox(groupOrientation);
    groupSmooth->setCheckable(true);
    groupSmooth->setTitle(QStringLiteral("smooth transition"));
    QVBoxLayout* vGroupDuration = new QVBoxLayout(groupSmooth);
    QDoubleSpinBox* editDuration = (QDoubleSpinBox*)labelEdit(vGroupDuration, "Duration:", true/*doubleEdit*/, false/*readOnly*/, -1/*strMaxWidth*/);
    orientationLayout->addRow(groupSmooth);
    editDuration->setValue(modelLoading->smoothTransitionDuration());
    editDuration->setSuffix(QString("sec"));
    editDuration->setRange(0.1, 2.0);
    editDuration->setSingleStep(0.2);
    QObject::connect(editDuration, SIGNAL(valueChanged(double)), modelLoading, SLOT(slotSmoothTransitionDurationChanged(double)));
    QObject::connect(groupSmooth, SIGNAL(toggled(bool)), modelLoading, SLOT(slotSmoothTransitionChanged(bool)));
    groupSmooth->setChecked(true);
    modelLoading->slotSmoothTransitionChanged(true);

    vLayout->addWidget(info);
    vLayout->addWidget(groupOrientation);
    vLayout->addWidget(groupVis);
    
    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
