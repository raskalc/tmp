#include "annotations.h"
#include <QActionGroup>
#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QLabel>
#include <QToolButton>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QFormLayout>
#include <QProgressBar>
#include <QComboBox>
#include <QCommandLinkButton>
#include <vsn_application.h>
#include <last.h>

static QSize sizeIcons = QSize(32, 32);

static QAction* createButton(const QString& fileName, QGroupBox* groupFilter, QHBoxLayout* fGroupLayout)
{
    QToolButton* filterBut = new QToolButton(groupFilter);
    filterBut->setIconSize(QSize(24, 24));
    QAction* actFilter = new QAction(QIcon(fileName), "", groupFilter);
    actFilter->setObjectName(QString("ID_") + fileName);
    actFilter->setCheckable(true);
    filterBut->setDefaultAction(actFilter);
    fGroupLayout->addWidget(filterBut);
    return actFilter;
}


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Annotations");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    Annotations* annotations = new Annotations();
    annotations->setMinimumSize(QSize(200, 100));
    annotations->headToolbar();
    if (!annotations->isValid())
    {
       delete annotations;
       return 0;
    }

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(annotations, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Annotations"));

    // Create control widgets

    QGroupBox* groupFilter = new QGroupBox(&widget);
    groupFilter->setTitle(QStringLiteral("Filter"));
    QHBoxLayout* fGroupLayout = new QHBoxLayout(groupFilter);
   // fGroupLayout->setContentsMargins(0, 0, 0, 0);
    //fGroupLayout->setSpacing(0);

    QComboBox* cmdSelect = new QComboBox();
    cmdSelect->addItem("SingleSelection", QVariant(1));
    cmdSelect->addItem("MultiSelection", QVariant(2));
    QObject::connect(cmdSelect, SIGNAL(currentIndexChanged(int)), annotations, SLOT(SelectModeChanged(int)));
    QObject::connect(annotations, SIGNAL(setSelectMode(int)), cmdSelect, SLOT(setCurrentIndex(int)));
    fGroupLayout->addWidget(cmdSelect);

    QActionGroup* actionGroupFilter = new QActionGroup(annotations);
    actionGroupFilter->setExclusive(false);

    actionGroupFilter->addAction(createButton(":/res/filterbody24x24.png", groupFilter, fGroupLayout))->setToolTip("Body");
    actionGroupFilter->addAction(createButton(":/res/filterface24x24.png", groupFilter, fGroupLayout))->setToolTip("Face");
    actionGroupFilter->addAction(createButton(":/res/filteredge24x24.png", groupFilter, fGroupLayout))->setToolTip("Edge");
    actionGroupFilter->addAction(createButton(":/res/filtervertex24x24.png", groupFilter, fGroupLayout))->setToolTip("Vertex");
    annotations->setGroupFilter(actionGroupFilter);

    QObject::connect(actionGroupFilter, SIGNAL(triggered(QAction*)), annotations, SLOT(slotFilterTriggered(QAction*)));

    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision annotations"));
    info->setDescription(QString::fromLatin1("This example shows how you can create annotations."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, annotations, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QFormLayout* buttonLayout = new QFormLayout();
    buttonLayout->setContentsMargins(6, 6, 6, 6); //setMargin(0);
    buttonLayout->setSpacing(0);

    QHBoxLayout* rowLayout1 = new QHBoxLayout();
    QToolButton* selectButton =  new QToolButton(&widget);
    selectButton->setCheckable(true);
    selectButton->setIconSize(sizeIcons);
    selectButton->setIcon(QIcon(":/res/select_32.png"));
    rowLayout1->addWidget(selectButton);
    QObject::connect(selectButton, SIGNAL(released()), annotations, SLOT(stopBuildDimensions()));
    QObject::connect(annotations, SIGNAL(setCheckedSelect(bool)), selectButton, SLOT(setChecked(bool)));

    QToolButton* linearButton = new QToolButton(&widget);
    linearButton->setCheckable(true);
    linearButton->setIconSize(sizeIcons);
    linearButton->setIcon(QIcon(":/res/lineardim.png"));
    rowLayout1->addWidget(linearButton);
    QObject::connect(linearButton, SIGNAL(released()), annotations, SLOT(createLinearDimensions()));
    QObject::connect(annotations, SIGNAL(setCheckedLinear(bool)), linearButton, SLOT(setChecked(bool)));

    QToolButton* angleButton = new QToolButton(&widget);
    angleButton->setCheckable(true);
    angleButton->setIconSize(sizeIcons);
    angleButton->setIcon(QIcon(":/res/angledim.png"));
    rowLayout1->addWidget(angleButton);
    QObject::connect(angleButton, SIGNAL(released()), annotations, SLOT(createAngleDimensions()));
    QObject::connect(annotations, SIGNAL(setCheckedAngle(bool)), angleButton, SLOT(setChecked(bool)));

    QToolButton* diameterButton = new QToolButton(&widget);
    diameterButton->setCheckable(true);
    diameterButton->setIconSize(sizeIcons);
    diameterButton->setIcon(QIcon(":/res/diameter.png"));
    rowLayout1->addWidget(diameterButton);
    QObject::connect(diameterButton, SIGNAL(released()), annotations, SLOT(createDiameterDimensions()));
    QObject::connect(annotations, SIGNAL(setCheckedDiameter(bool)), diameterButton, SLOT(setChecked(bool)));

    QToolButton* radialButton = new QToolButton(&widget);
    radialButton->setCheckable(true);
    radialButton->setIconSize(sizeIcons);
    radialButton->setIcon(QIcon(":/res/radius.png"));
    rowLayout1->addWidget(radialButton);
    QObject::connect(radialButton, SIGNAL(released()), annotations, SLOT(createRadialDimensions()));
    QObject::connect(annotations, SIGNAL(setCheckedRadial(bool)), radialButton, SLOT(setChecked(bool)));


    QToolButton* commentButton = new QToolButton(&widget);
    commentButton->setCheckable(true);
    commentButton->setIconSize(sizeIcons);
    commentButton->setIcon(QIcon(":/res/comment3D_32.png"));
    rowLayout1->addWidget(commentButton);
    QObject::connect(commentButton, SIGNAL(released()), annotations, SLOT(createComment()));
    QObject::connect(annotations, SIGNAL(setCheckedComment(bool)), commentButton, SLOT(setChecked(bool)));

    QPushButton* button = new QPushButton(&widget);
    button->setText("Delete object");
    button->setEnabled(false);
    QObject::connect(annotations, &Annotations::setDeleteEnabled, button, &QPushButton::setEnabled);
    QObject::connect(button, &QPushButton::released, annotations, &Annotations::deleteObject);

    buttonLayout->addRow(rowLayout1);

    vLayout->addWidget(info);
    vLayout->addLayout(buttonLayout);
    vLayout->addWidget(groupFilter);
    vLayout->addWidget(button);

    annotations->setMainLayout(vLayout);
    annotations->updateButtons();
    
    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
