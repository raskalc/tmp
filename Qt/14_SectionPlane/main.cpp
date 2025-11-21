#include <QApplication>
#include <QBoxLayout>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QCommandLinkButton>
#include <QListWidget>
#include <QLabel>
#include <QFormLayout>
#include <QRadioButton>
#include "sectionplane.h"
#include <last.h>


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Section plane");
    app.setOrganizationName("C3DLabs");
    if (!QtVision::activateLicense())
        return 0;
    SectionPlaneEditor* editor = new SectionPlaneEditor();
    editor->setMinimumSize(QSize(200, 100));
    if (!editor->isValid())
    {
        delete editor;
        return 0;
    }

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(editor, 1);
    hLayout->addLayout(vLayout);

    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision SectionPlane"));
    info->setDescription(QString::fromLatin1("You can modify options to change representation of SectionPlane."));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, editor, &QtVision::QtOpenGLWidget::showCompanyWebSite);
    // Section planes list
    auto planesList = new QListWidget(&widget);
    for (size_t i = 0, c = SectionPlaneEditor::GetSectionPlanesCount(); i < c; ++i)
        planesList->addItem(QStringLiteral("Section plane %1").arg(i + 1));

    planesList->setFixedHeight(80);
    planesList->setCurrentRow(0);

    QCheckBox* enable = new QCheckBox(&widget);
    enable->setChecked(true);
    enable->setText(QStringLiteral("Enable section plane"));
    enable->setMinimumWidth(100);

    QCheckBox* invert = new QCheckBox(&widget);
    invert->setText(QStringLiteral("Reverse direction of section"));
    invert->setChecked(false);

    QCheckBox* closed = new QCheckBox(&widget);
    closed->setText(QStringLiteral("Close section plane"));
    closed->setChecked(true);

    // position offset of section plane
    QDoubleSpinBox* offset = new QDoubleSpinBox(&widget);
    offset->setRange(-1000,1000);
    offset->setValue(-30);
    offset->setEnabled(false);

    // first angle of section plane direction
    QDoubleSpinBox* a1 = new QDoubleSpinBox(&widget);
    a1->setRange(0, 359);
    a1->setValue(90);
    a1->setEnabled(false);

    // second angle of section plane direction
    QDoubleSpinBox* a2 = new QDoubleSpinBox(&widget);
    a2->setRange(0, 359);
    a2->setValue(90);
    a2->setEnabled(false);

    // check changing section plane with controller
    QCheckBox* controller = new QCheckBox(&widget);
    controller->setText(QStringLiteral("Change section plane with controller"));
    controller->setChecked(true);

    // check changing section plane with controller by free section placement
    QRadioButton* freeSection = new QRadioButton(&widget);
    freeSection->setText(QStringLiteral("free section placement"));
    freeSection->setChecked(false);
    freeSection->setEnabled(controller->isChecked());

    // check changing section plane with controller by offset section plane
    QRadioButton* offsetSection = new QRadioButton(&widget);
    offsetSection->setText(QStringLiteral("offset section plane"));
    offsetSection->setChecked(true);
    offsetSection->setEnabled(controller->isChecked());
    

    vLayout->addWidget(info);
    vLayout->addWidget(new QLabel(QStringLiteral("Section planes:"), &widget));
    vLayout->addWidget(planesList, 0);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->addWidget(enable);
    formLayout->addWidget(invert);
    formLayout->addWidget(closed);
    formLayout->addRow(QStringLiteral("Angle 1"),a1);
    formLayout->addRow(QStringLiteral("Angle 2"),a2);
    formLayout->addRow(QStringLiteral("Offset"), offset);
    formLayout->addWidget(controller);
    formLayout->addWidget(freeSection);
    formLayout->addWidget(offsetSection);

    vLayout->addLayout(formLayout);
    vLayout->addStretch(1);
    
    //Connect
    QObject::connect(planesList, &QListWidget::currentRowChanged, [&](int index)
    {
        editor->planeSelect(index);
        a1->setValue(editor->GetAngle1());
        a2->setValue(editor->GetAngle2());
        offset->setValue(editor->GetOffset());

        enable->setChecked(editor->IsEnabled());
        closed->setChecked(editor->IsClosed());
        invert->setChecked(editor->IsInverted());
    }); 

    QObject::connect(offset,  SIGNAL(valueChanged(double)), editor, SLOT(offsetChanged(double)));
    QObject::connect(a1,      SIGNAL(valueChanged(double)), editor, SLOT(angleA1Changed(double)));
    QObject::connect(a2,      SIGNAL(valueChanged(double)), editor, SLOT(angleA2Changed(double)));

    QObject::connect(enable, SIGNAL(stateChanged(int)), editor, SLOT(enableChanged(int)));
    QObject::connect(invert, SIGNAL(stateChanged(int)), editor, SLOT(invertChanged(int)));
    QObject::connect(closed, SIGNAL(stateChanged(int)), editor, SLOT(closeChanged(int)));

    QObject::connect(controller, &QCheckBox::stateChanged, [&]()
    {
        offset->setEnabled(!controller->checkState());
        a1->setEnabled(!controller->checkState());
        a2->setEnabled(!controller->checkState());
        freeSection->setEnabled(controller->checkState());
        offsetSection->setEnabled(controller->checkState());
        editor->controllerChanged(controller->checkState());
    }); 

    QObject::connect(freeSection, SIGNAL(toggled(bool)), editor, SLOT(freeSectionChanged(bool)));
    QObject::connect(offsetSection, SIGNAL(toggled(bool)), editor, SLOT(offsetSectionChanged(bool)));


    QObject::connect(editor, &SectionPlaneEditor::updateParameters, [&]()
    {
        a1->setValue(editor->GetAngle1());
        a2->setValue(editor->GetAngle2());
        offset->setValue(editor->GetOffset());
    });

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
