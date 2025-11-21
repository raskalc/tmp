#include "heightmap.h"
#include <QCommandLinkButton>
#include <QBoxLayout>
#include <QListWidget>
#include <vsn_segmentfeatures.h>
#include <last.h>

using namespace VSN;

//-----------------------------------------------------------------------------
// 
// ---
HeightMapWidget::HeightMapWidget(QWidget* pParent)
    : QtVision::QtOpenGLSceneWidget(pParent)
{
    createScene();
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
void HeightMapWidget::createScene()
{
    SceneSegment* pRootSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pRootSegment != nullptr);
    HeightMapSurfaceRep* pHeightMapRep = new HeightMapSurfaceRep();
    m_pHeightMapRep = pHeightMapRep;
    Object::Connect(m_pHeightMapRep, &HeightMapSurfaceRep::OnHeightMapModified, this, &HeightMapWidget::OnHeightMapModified);
    SceneSegment* pSegHeightMap = new SceneSegment(pHeightMapRep, pRootSegment);
    pSegHeightMap->AddFeature(new Features::DoubleSidedLighting());
}

//-----------------------------------------------------------------------------
// 
// ---
void HeightMapWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 300.0));
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
}

//-----------------------------------------------------------------------------
// 
// ---
void HeightMapWidget::OnHeightMapModified(unsigned char* dataHeight)
{
    VSN_UNUSED(dataHeight);
    std::set<Material*> set = m_pHeightMapRep->GetMaterials(); Q_ASSERT(set.size() == 1);
    (*set.begin())->SetDiffuse(Color(179, 116, 55));
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    QApplication::restoreOverrideCursor();
}

//-----------------------------------------------------------------------------
// 
// ---
void HeightMapWidget::currentImageChanged(QListWidgetItem* current, QListWidgetItem* previous)
{
    Q_UNUSED(previous)
    if (current != nullptr)
    {
        QImage image = current->data(QListWidgetItem::UserType).value<QImage>();
        if (!image.isNull())
        {
            QImage heightImage = image;
            if (heightImage.format() != QImage::Format_RGB32)
                heightImage = heightImage.convertToFormat(QImage::Format_RGB32);
            m_pHeightMapRep->SetHeightMap(heightImage.bits(), heightImage.width(), heightImage.height());
            QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
        }
    }
}

/**/
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("HeightMapSurface");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    HeightMapWidget* heightMap = new HeightMapWidget;

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(heightMap, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("HeightMapSurface"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision height map"));
    info->setDescription(QString::fromLatin1("This example shows height map."));
    info->setIconSize(QSize(0, 0));
    QObject::connect(info, &QPushButton::clicked, heightMap, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QListWidget* imageList = new QListWidget();
    imageList->setIconSize(QSize(128, 128));
    imageList->insertItem(0, new QListWidgetItem(QIcon(QPixmap(":res/nasa_plymouth_600.png")),     "Nasa\nPlymouth"));
    imageList->item(0)->setTextAlignment(Qt::AlignCenter);
    imageList->item(0)->setData(QListWidgetItem::UserType, QImage(":res/nasa_plymouth_600.png"));

    imageList->insertItem(1, new QListWidgetItem(QIcon(QPixmap(":res/nasa_invercargill_600.png")), "Nasa\nInvercargill"));
    imageList->item(1)->setTextAlignment(Qt::AlignCenter);
    imageList->item(1)->setData(QListWidgetItem::UserType, QImage(":res/nasa_invercargill_600.png"));

    imageList->insertItem(2, new QListWidgetItem(QIcon(QPixmap(":res/nasa_ruapehu_256.png")),      "Nasa\nRuapehu"));
    imageList->item(2)->setTextAlignment(Qt::AlignCenter);
    imageList->item(2)->setData(QListWidgetItem::UserType, QImage(":res/nasa_ruapehu_256.png"));

    imageList->insertItem(3, new QListWidgetItem(QIcon(QPixmap(":res/nasa_wellington_256.png")),   "Nasa\nWellington"));
    imageList->item(3)->setTextAlignment(Qt::AlignCenter);
    imageList->item(3)->setData(QListWidgetItem::UserType, QImage(":res/nasa_wellington_256.png"));

    imageList->insertItem(4, new QListWidgetItem(QIcon(QPixmap(":res/nasa_heightmap.png")),        "Nasa\nheightmap"));
    imageList->item(4)->setTextAlignment(Qt::AlignCenter);
    imageList->item(4)->setData(QListWidgetItem::UserType, QImage(":res/nasa_heightmap.png"));
//    imageList->setCurrentRow(0);
    QObject::connect(imageList, SIGNAL(currentItemChanged(QListWidgetItem*, QListWidgetItem*)), 
        heightMap, SLOT(currentImageChanged(QListWidgetItem*, QListWidgetItem*)));
    imageList->setCurrentRow(0);


    vLayout->addWidget(info);
    vLayout->addWidget(imageList, 0);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}

