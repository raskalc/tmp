#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QCommandLinkButton>
#include <QComboBox>
#include "grabImage.h"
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
    app.setApplicationName("Grab Image");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    GrabImage* pGrabImage = new GrabImage();
    pGrabImage->setMinimumSize(QSize(200, 100));
    if (!pGrabImage->isValid())
    {
        delete pGrabImage;
        return 0;
    }

    QtVision::QtAutoHideWindow* pAutoHideWindow = pGrabImage->headToolbar();
    pAutoHideWindow->toolBar()->setAllowedAreas(Qt::TopToolBarArea);

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pGrabImage, 1);
    hLayout->addLayout(vLayout);
    widget.setWindowTitle(QStringLiteral("Grab Image"));
    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision grab image"));
    info->setIconSize(QSize(0,0));
    // добавить предопределенные размеры в список
    QStringList listOfPredefinedSize;
    int defaultSize = 0;
    auto fill = [&listOfPredefinedSize, pGrabImage, &defaultSize](int w, int h, bool _default = false) {
        if (_default)
            defaultSize = listOfPredefinedSize.size();
        listOfPredefinedSize << QString("%1 x %2").arg(w).arg(h);
        pGrabImage->m_predefinedSizes.append(QSize(w, h));
        if (_default)
            pGrabImage->m_curImageSize = QSize(w, h);
    };
    fill(7680, 4320); // 0
    fill(4096, 3072); // 1
    fill(3840, 2160); // 2
    fill(1920, 1080); // 3
    fill(1600, 1200, true); // 4
    fill(1440, 900);  // 5
    fill(1280, 1024); // 6
    fill(1280, 800);  // 7
    fill(1152, 720);  // 8
    fill(1024, 768);  // 9
    fill(800, 600);   // 10
    fill(720, 480);   // 11
    fill(640, 480);   // 12
    fill(320, 240);   // 13

    pGrabImage->m_imagelabel.setFixedHeight(pGrabImage->height()/2);
    pGrabImage->m_imagelabel.setFixedWidth(pGrabImage->width()/2);
    pGrabImage->m_imagelabel.setAlignment(Qt::AlignCenter);

    QGroupBox* groupImage = new QGroupBox(&widget);
    groupImage->setTitle(QObject::tr("Previe image"));
    QVBoxLayout* vGroupImage = new QVBoxLayout(groupImage);
    QLabel* labelimage = &pGrabImage->m_imagelabel;
    vGroupImage->addWidget(labelimage);
    vGroupImage->setDirection(QBoxLayout::Direction::RightToLeft);

    QGroupBox* groupDefaultSize= new QGroupBox(&widget);
    groupDefaultSize->setTitle(QObject::tr("Size image"));
    QVBoxLayout* vGroupdefaultSize = new QVBoxLayout(groupDefaultSize);
    QHBoxLayout* hGroupsdefaultLayout = new QHBoxLayout();
    QLabel* labelsize = new QLabel("Size:");
    QComboBox* combosize = new QComboBox();
    combosize->blockSignals(true);
    combosize->addItems(listOfPredefinedSize);
    combosize->blockSignals(false);
    combosize->setCurrentIndex(defaultSize);
    hGroupsdefaultLayout->addWidget(labelsize);
    hGroupsdefaultLayout->addWidget(combosize);
    vGroupdefaultSize->addLayout(hGroupsdefaultLayout);

    QCheckBox* checkbox = new QCheckBox("Aspect Ratio");
    checkbox->setChecked(true);
    vGroupdefaultSize->addWidget(checkbox);

    QGroupBox* groupCustomtSize = new QGroupBox(&widget);
    groupCustomtSize->setCheckable(true);
    groupCustomtSize->setChecked(false);
    groupCustomtSize->setTitle(QObject::tr("Custom size image"));
   
    QVBoxLayout* vGroupCustomSize = new QVBoxLayout(groupCustomtSize);
    QHBoxLayout* hGroupsdCustomLayout1 = new QHBoxLayout();
    QHBoxLayout* hGroupsdCustomLayout2 = new QHBoxLayout();

    QLabel* labelWidth = new QLabel();
    labelWidth->setText("Width");
    QSpinBox* spinBoxWidthPixel = new QSpinBox();
    hGroupsdCustomLayout1->addWidget(labelWidth);
    hGroupsdCustomLayout1->addWidget(spinBoxWidthPixel);
    spinBoxWidthPixel->setRange(1, 7680);
    spinBoxWidthPixel->setValue(pGrabImage->m_curImageSize.width());

    QLabel* labelHeight = new QLabel();
    labelHeight->setText("Height");
    QSpinBox* spinBoxHeightPixel = new QSpinBox();
    hGroupsdCustomLayout2->addWidget(labelHeight);
    hGroupsdCustomLayout2->addWidget(spinBoxHeightPixel);
    spinBoxHeightPixel->setRange(1, 4320);
    spinBoxHeightPixel->setValue(pGrabImage->m_curImageSize.height());

    vGroupCustomSize->addLayout(hGroupsdCustomLayout1);
    vGroupCustomSize->addLayout(hGroupsdCustomLayout2);

    QGroupBox* groupBackgraund = new QGroupBox(&widget);
    groupBackgraund->setTitle(QObject::tr("Backgraund"));
    QVBoxLayout* vGroupBackgraund = new QVBoxLayout(groupBackgraund);
    QHBoxLayout* hLayoutBackgraund1 = new QHBoxLayout();
    QHBoxLayout* hLayoutBackgraund2 = new QHBoxLayout();
    QLabel* labelsBackgraund = new QLabel("Backgraund:");
    QComboBox* comboBackgraund = new QComboBox();
    comboBackgraund->addItems({"Standard","Transparent", "Color", "Image"});
   
    hLayoutBackgraund1->addWidget(labelsBackgraund);
    hLayoutBackgraund1->addWidget(comboBackgraund);
    QPushButton* buttonColor = new QPushButton("Color");
    buttonColor->setIcon(QIcon(":/res/backgroundcolor.png"));
    buttonColor->setMaximumWidth(comboBackgraund->width() / 4);
    hLayoutBackgraund2->addWidget(buttonColor);

    QPushButton* buttonImage = new QPushButton("Image");
    buttonImage->setIcon(QIcon(":/res/imagebackground.png"));
    buttonImage->setMaximumWidth(comboBackgraund->width() / 4);
    hLayoutBackgraund2->addWidget(buttonImage);

    vGroupBackgraund->addLayout(hLayoutBackgraund1);
    vGroupBackgraund->addLayout(hLayoutBackgraund2);
    buttonColor->setEnabled(false);
    buttonImage->setEnabled(false);
  
    QCheckBox* ckekVW = new QCheckBox("Hide view widgets");
    ckekVW->setChecked(true);

    QCheckBox* ckekSW = new QCheckBox("Hide scene widgets");
    ckekSW->setChecked(true);

    vGroupBackgraund->addWidget(ckekVW);
    vGroupBackgraund->addWidget(ckekSW);

    QPushButton* rectButton = new QPushButton("Rectangle");
    rectButton->setCheckable(true);

    QHBoxLayout* vCamera = new QHBoxLayout();
    QPushButton* cameraButton = new QPushButton("Init camera");
    QPushButton* resetButton = new QPushButton("Reset camera");
    vCamera->addWidget(cameraButton);
    vCamera->addWidget(resetButton);

    QPushButton* saveButton = new QPushButton("Save image");
    saveButton->setIcon(QIcon(":/res/save_file32.png"));

    QObject::connect(comboBackgraund, (void (QComboBox::*)(int))& QComboBox::activated, [&](int index)
        {
            pGrabImage->activated(index);
            buttonColor->setEnabled(false);
            buttonImage->setEnabled(false);
            switch (index)
            {
            case 2:
                buttonColor->setEnabled(true);
                break;
            case 3:
                buttonImage->setEnabled(true);
                break;
            default:
                break;
            }
        });
    QObject::connect(ckekVW, SIGNAL(stateChanged(int)), pGrabImage, SLOT(checkVW(int)));
    QObject::connect(ckekSW, SIGNAL(stateChanged(int)), pGrabImage, SLOT(checkSW(int)));
    QObject::connect(checkbox, SIGNAL(stateChanged(int)), pGrabImage,SLOT(checkAspectRatio(int)));
    QObject::connect(groupCustomtSize, (void (QGroupBox::*)(bool))& QGroupBox::clicked, [&](bool bValue)
        {
            groupDefaultSize->setEnabled(!bValue);
        });
    QObject::connect(info, &QPushButton::clicked, pGrabImage, &QtVision::QtOpenGLWidget::showCompanyWebSite);
    QObject::connect(combosize, (void (QComboBox::*)(int))& QComboBox::activated, [&](int index)
        {
            pGrabImage->activatedCurentSize(index);
            spinBoxWidthPixel->setValue(pGrabImage->m_curImageSize.width());
            spinBoxHeightPixel->setValue(pGrabImage->m_curImageSize.height());
        });
    QObject::connect(spinBoxHeightPixel, SIGNAL(valueChanged(int)), pGrabImage, SLOT(changedHeight(int)));
    QObject::connect(spinBoxWidthPixel, SIGNAL(valueChanged(int)), pGrabImage, SLOT(changedWidth(int)));
    QObject::connect(buttonColor, &QCommandLinkButton::released, pGrabImage, &GrabImage::changeColor);
    QObject::connect(buttonImage, &QCommandLinkButton::released, pGrabImage, &GrabImage::changImage);
    QObject::connect(rectButton, &QPushButton::clicked, pGrabImage, &GrabImage::setEnableRect);
    QObject::connect(cameraButton, &QCommandLinkButton::released, pGrabImage, &GrabImage::initCamera);
    QObject::connect(resetButton, &QCommandLinkButton::released, pGrabImage, &GrabImage::resetCamera);
    QObject::connect(saveButton, &QCommandLinkButton::released, pGrabImage, &GrabImage::toImage);

    // add
    vLayout->addWidget(info);
    vLayout->addWidget(groupImage );
    vLayout->addWidget(groupDefaultSize);
    vLayout->addWidget(groupCustomtSize);
    vLayout->addWidget(groupBackgraund);
    vLayout->addLayout(vCamera);
    vLayout->addWidget(rectButton);
    vLayout->addWidget(saveButton);
    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
