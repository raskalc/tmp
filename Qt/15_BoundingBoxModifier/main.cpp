#include <QApplication>
#include <QLabel>
#include <QBoxLayout>
#include <QCheckBox>
#include <QGroupBox>
#include <QDoubleSpinBox>
#include <QCommandLinkButton>
#include "boundingboxmodifier.h"

#include <last.h>

enum TypeWidget
{
    spinBox,
    doubleSpinBox,
};

static QWidget* createLabelEdit(QVBoxLayout* vGroupLayout, const QString& str, TypeWidget type, int strMaxWidth = -1)
{
    QWidget* lineEdit = nullptr;
    if (type == spinBox)
        lineEdit = new QSpinBox();
    else if (type == doubleSpinBox)
    {
        lineEdit = new QDoubleSpinBox();
        ((QDoubleSpinBox*)lineEdit)->setDecimals(1);
    }

    if (lineEdit == nullptr)
        return lineEdit;

    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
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
    Math::SetMultithreadedMode(mtm_Off);
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("BoundingBox Modifier");
    app.setOrganizationName("C3DLabs");
    if (!QtVision::activateLicense())
        return 0;

    BoundingBoxModifier* modifier = new BoundingBoxModifier();
    modifier->setMinimumSize(QSize(200, 100));
    modifier->headToolbar();

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(modifier, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("BoundingBox Modifier"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision BoundingBox modifications"));
    info->setDescription(QString::fromLatin1("You can modify options to change representation of BoundingBox."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, modifier, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* group = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayout = new QVBoxLayout(group);

    group->setTitle(QStringLiteral("BoundingBox"));
    group->setChecked(true);
    group->setCheckable(true);
    QObject::connect(group, SIGNAL(toggled(bool)), modifier, SLOT(visibleBoundingBoxChanged(bool)));

    QLabel* labelBoundingBoxWidth = new QLabel(QStringLiteral("Edge Thickness"), group);
    QDoubleSpinBox* widthSB = new QDoubleSpinBox(group);
    widthSB->setRange(1.0, 8.0);
    widthSB->setValue(modifier->boundingBoxEdgeWidth());
    QObject::connect(widthSB, SIGNAL(valueChanged(double)), modifier, SLOT(widthBoundingBoxChanged(double)));

    // X - axis -----------------------------------------------------------------------------------------------
    QGroupBox* groupX = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayoutX = new QVBoxLayout(groupX);

    groupX->setTitle(QStringLiteral("Axis X"));
    groupX->setChecked(true);
    groupX->setCheckable(true);

    QCheckBox* visibleLabelsCB_X = new QCheckBox(QStringLiteral("Visible Labels"), groupX);
    visibleLabelsCB_X->setChecked(true);

    QCheckBox* visibleTipsCB_X = new QCheckBox(QStringLiteral("Visible Tip"), groupX);
    visibleTipsCB_X->setChecked(true);

    QCheckBox* autoAdjustOriginCB_X = new QCheckBox(QStringLiteral("Auto Origin"), groupX);
    autoAdjustOriginCB_X->setChecked(true);

    QCheckBox* reversedCB_X = new QCheckBox(QStringLiteral("Reversed"), groupX);
    reversedCB_X->setChecked(false);

    vGroupLayoutX->addWidget(visibleTipsCB_X);
    vGroupLayoutX->addWidget(visibleLabelsCB_X);
    vGroupLayoutX->addWidget(autoAdjustOriginCB_X);
    vGroupLayoutX->addWidget(reversedCB_X);

    QSpinBox* segmentCountSB_X = (QSpinBox*)createLabelEdit(vGroupLayoutX, QObject::tr("Count"), spinBox);
    segmentCountSB_X->setRange(1, 10);
    segmentCountSB_X->setValue(5);

    QSpinBox* fontSize_X = (QSpinBox*)createLabelEdit(vGroupLayoutX, QObject::tr("Font Size"), spinBox);
    fontSize_X->setRange(10, 28);
    fontSize_X->setValue(18);

    QDoubleSpinBox* widthAxis_X = (QDoubleSpinBox*)createLabelEdit(vGroupLayoutX, QObject::tr("Axis Thickness"), doubleSpinBox);
    widthAxis_X->setRange(1.0, 8.0);
    widthAxis_X->setValue(modifier->axisWidth(AxisOrientationX));

    QObject::connect(groupX, SIGNAL(toggled(bool)), modifier, SLOT(visibleXChanged(bool)));
    QObject::connect(visibleTipsCB_X, SIGNAL(stateChanged(int)), modifier, SLOT(visibleTipsXChanged(int)));
    QObject::connect(visibleLabelsCB_X, SIGNAL(stateChanged(int)), modifier, SLOT(visibleLabelsXChanged(int)));
    QObject::connect(autoAdjustOriginCB_X, SIGNAL(stateChanged(int)), modifier, SLOT(autoOriginXChanged(int)));
    QObject::connect(reversedCB_X, SIGNAL(stateChanged(int)), modifier, SLOT(reversedXChanged(int)));
    QObject::connect(segmentCountSB_X, SIGNAL(valueChanged(int)), modifier, SLOT(segmentCountXChanged(int)));
    QObject::connect(widthAxis_X, SIGNAL(valueChanged(double)), modifier, SLOT(widthXAxisChanged(double)));
    QObject::connect(fontSize_X, SIGNAL(valueChanged(int)), modifier, SLOT(fontSizeXAxisChanged(int)));

    // Y - axis -----------------------------------------------------------------------------------------------
    QGroupBox* groupY = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayoutY = new QVBoxLayout(groupY);

    groupY->setTitle(QStringLiteral("Axis Y"));
    groupY->setChecked(true);
    groupY->setCheckable(true);

    QCheckBox* visibleLabelsCB_Y = new QCheckBox(QStringLiteral("Visible Labels"), groupY);
    visibleLabelsCB_Y->setChecked(true);

    QCheckBox* visibleTipsCB_Y = new QCheckBox(QStringLiteral("Visible Tip"), groupY);
    visibleTipsCB_Y->setChecked(true);

    QCheckBox* autoAdjustOriginCB_Y = new QCheckBox(QStringLiteral("Auto Origin"), groupY);
    autoAdjustOriginCB_Y->setChecked(true);

    QCheckBox* reversedCB_Y = new QCheckBox(QStringLiteral("Reversed"), groupY);
    reversedCB_Y->setChecked(false);

    vGroupLayoutY->addWidget(visibleTipsCB_Y);
    vGroupLayoutY->addWidget(visibleLabelsCB_Y);
    vGroupLayoutY->addWidget(autoAdjustOriginCB_Y);
    vGroupLayoutY->addWidget(reversedCB_Y);

    QSpinBox* segmentCountSB_Y = (QSpinBox*)createLabelEdit(vGroupLayoutY, QObject::tr("Count"), spinBox);
    segmentCountSB_Y->setRange(1, 10);
    segmentCountSB_Y->setValue(5);

    QSpinBox* fontSize_Y = (QSpinBox*)createLabelEdit(vGroupLayoutY, QObject::tr("Font Size"), spinBox);
    fontSize_Y->setRange(10, 28);
    fontSize_Y->setValue(18);

    QDoubleSpinBox* widthAxis_Y = (QDoubleSpinBox*)createLabelEdit(vGroupLayoutY, QObject::tr("Axis Thickness"), doubleSpinBox);
    widthAxis_Y->setRange(1.0, 8.0);
    widthAxis_Y->setValue(modifier->axisWidth(AxisOrientationY));

    QObject::connect(groupY, SIGNAL(toggled(bool)), modifier, SLOT(visibleYChanged(bool)));
    QObject::connect(visibleTipsCB_Y, SIGNAL(stateChanged(int)), modifier, SLOT(visibleTipsYChanged(int)));
    QObject::connect(visibleLabelsCB_Y, SIGNAL(stateChanged(int)), modifier, SLOT(visibleLabelsYChanged(int)));
    QObject::connect(autoAdjustOriginCB_Y, SIGNAL(stateChanged(int)), modifier, SLOT(autoOriginYChanged(int)));
    QObject::connect(reversedCB_Y, SIGNAL(stateChanged(int)), modifier, SLOT(reversedYChanged(int)));
    QObject::connect(segmentCountSB_Y, SIGNAL(valueChanged(int)), modifier, SLOT(segmentCountYChanged(int)));
    QObject::connect(widthAxis_Y, SIGNAL(valueChanged(double)), modifier, SLOT(widthYAxisChanged(double)));
    QObject::connect(fontSize_Y, SIGNAL(valueChanged(int)), modifier, SLOT(fontSizeYAxisChanged(int)));

    // Z - axis -----------------------------------------------------------------------------------------------
    QGroupBox* groupZ = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayoutZ = new QVBoxLayout(groupZ);

    groupZ->setTitle(QStringLiteral("Axis Z"));
    groupZ->setChecked(true);
    groupZ->setCheckable(true);

    QCheckBox* visibleLabelsCB_Z = new QCheckBox(QStringLiteral("Visible Labels"), groupZ);
    visibleLabelsCB_Z->setChecked(true);

    QCheckBox* visibleTipsCB_Z = new QCheckBox(QStringLiteral("Visible Tip"), groupZ);
    visibleTipsCB_Z->setChecked(true);

    QCheckBox* autoAdjustOriginCB_Z = new QCheckBox(QStringLiteral("Auto Origin"), groupZ);
    autoAdjustOriginCB_Z->setChecked(true);

    QCheckBox* reversedCB_Z = new QCheckBox(QStringLiteral("Reversed"), groupZ);
    reversedCB_Z->setChecked(false);

    vGroupLayoutZ->addWidget(visibleTipsCB_Z);
    vGroupLayoutZ->addWidget(visibleLabelsCB_Z);
    vGroupLayoutZ->addWidget(autoAdjustOriginCB_Z);
    vGroupLayoutZ->addWidget(reversedCB_Z);

    QSpinBox* segmentCountSB_Z = (QSpinBox*)createLabelEdit(vGroupLayoutZ, QObject::tr("Count"), spinBox);
    segmentCountSB_Z->setRange(1, 10);
    segmentCountSB_Z->setValue(5);

    QSpinBox* fontSize_Z = (QSpinBox*)createLabelEdit(vGroupLayoutZ, QObject::tr("Font Size"), spinBox);
    fontSize_Z->setRange(10, 28);
    fontSize_Z->setValue(18);

    QDoubleSpinBox* widthAxis_Z = (QDoubleSpinBox*)createLabelEdit(vGroupLayoutZ, QObject::tr("Axis Thickness"), doubleSpinBox);
    widthAxis_Z->setRange(1.0, 8.0);
    widthAxis_Z->setValue(modifier->axisWidth(AxisOrientationZ));

    QObject::connect(groupZ, SIGNAL(toggled(bool)), modifier, SLOT(visibleZChanged(bool)));
    QObject::connect(visibleTipsCB_Z, SIGNAL(stateChanged(int)), modifier, SLOT(visibleTipsZChanged(int)));
    QObject::connect(visibleLabelsCB_Z, SIGNAL(stateChanged(int)), modifier, SLOT(visibleLabelsZChanged(int)));
    QObject::connect(autoAdjustOriginCB_Z, SIGNAL(stateChanged(int)), modifier, SLOT(autoOriginZChanged(int)));
    QObject::connect(reversedCB_Z, SIGNAL(stateChanged(int)), modifier, SLOT(reversedZChanged(int)));
    QObject::connect(segmentCountSB_Z, SIGNAL(valueChanged(int)), modifier, SLOT(segmentCountZChanged(int)));
    QObject::connect(widthAxis_Z, SIGNAL(valueChanged(double)), modifier, SLOT(widthZAxisChanged(double)));
    QObject::connect(fontSize_Z, SIGNAL(valueChanged(int)), modifier, SLOT(fontSizeZAxisChanged(int)));

    vGroupLayout->addWidget(labelBoundingBoxWidth);
    vGroupLayout->addWidget(widthSB);
//    vGroupLayout->addWidget(groupX);
//    vGroupLayout->addWidget(groupY);
//    vGroupLayout->addWidget(groupZ);

    vLayout->addWidget(info);
    vLayout->addWidget(group);
    vLayout->addWidget(groupX);
    vLayout->addWidget(groupY);
    vLayout->addWidget(groupZ);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
