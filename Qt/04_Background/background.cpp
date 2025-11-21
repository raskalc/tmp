#include <QApplication>

#include <qt_openglwidget.h>
#include <QMainWindow>
#include <QMouseEvent>
#include <QPainter>
#include <vsn_geomsamples.h>
#include <last.h>

using namespace VSN;

/* Background */
class Background : public QtVision::QtOpenGLSceneWidget
{
public:
    explicit Background(QWidget* parent = nullptr);
private:
    virtual void initializeGL();
    virtual void paintGL();
private:
    void animation();
    void switchBackground();
protected:
    virtual void mousePressEvent(QMouseEvent *event);
private:
    int m_switch;
    BoxRep* m_pBoxRep;
};

//-----------------------------------------------------------------------------
// 
// ---
Background::Background(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_pBoxRep(GeometryFactory::Instance()->CreateBox(1.5, 1.5, 1.5))
    , m_switch(0)
{
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    format.setSwapInterval(0);
    setFormat(format);

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    new SceneSegment(m_pBoxRep, pTopSegment);
}

//-----------------------------------------------------------------------------
// 
// ---
void Background::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    switchBackground();
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->ZoomToFit(m_pBoxRep->GetBoundingBox());
    if (OrientationMarker* pMarker = graphicsView()->GetOrientationMarker())
        pMarker->SetVisible(false);
}

//-----------------------------------------------------------------------------
// 
// ---
void Background::paintGL()
{
    QtOpenGLSceneWidget::paintGL();
    animation();
}

//-----------------------------------------------------------------------------
// 
// ---
void Background::animation()
{
    MbCartPoint3D rotationCenter;
    MbCube cube = m_pBoxRep->GetBoundingBox();
    cube.GetCenter( rotationCenter );

    double sign = viewport()->GetCamera()->GetDefaultUpVector() * viewport()->GetCamera()->GetUpVector();
    sign = sign <= 0.0 ? 1.0 : sign / fabs(sign);
    viewport()->GetCamera()->RotateAbout(viewport()->GetCamera()->GetDefaultUpVector(), sign * 0.03, rotationCenter);
    update();
}

/// create vision image from Qimage
static inline Image ConvertToImage(const QImage& srcImage)
{
    QImage image = srcImage;
    /// convert to vision image
    Image::Format format = Image::Format::UINT32;
    image = image.convertToFormat(QImage::Format_RGBA8888);
    image = image.mirrored();
    image = image.rgbSwapped();

    Image result;
    result.Init(image.width(), image.height(), format, (const unsigned char*)image.bits());
    return result;
}

//-----------------------------------------------------------------------------
// 
// ---
void Background::switchBackground()
{
    makeCurrent();
    viewport()->DeleteBackgroundImage();
    if (m_switch == 0)
        viewport()->SetBackgroundColour(Color(197, 197, 197));
    else if (m_switch == 1)
        viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    else if (m_switch == 2)
    {
        QImage imageBackground = QImage(800, 480, QImage::Format_ARGB32_Premultiplied);
        imageBackground.fill(qRgba(0, 0, 0, 0));
        QPainter p(&imageBackground);
        QRect boundingRect(QPoint(0, 0), imageBackground.size());
        QLinearGradient linearGradient(boundingRect.bottomRight(), boundingRect.topRight());
        linearGradient.setColorAt(0.0, Qt::red);
        linearGradient.setColorAt(1.0, Qt::green);
        p.fillRect(boundingRect, QBrush(linearGradient));
        viewport()->LoadBackgroundImage(ConvertToImage(imageBackground.copy()));
    }
    else if (m_switch == 3)
    {
        QImage imageBackground = QImage(800, 480, QImage::Format_ARGB32_Premultiplied);
        imageBackground.fill(qRgba(0, 0, 0, 0));
        QPainter p(&imageBackground);
        QRect boundingRect(QPoint(0, 0), imageBackground.size());
        double radius = qMax(imageBackground.width(), imageBackground.height()) / 2.0;
        QRadialGradient radialGradient(QPointF(radius, radius), radius,
            QPointF(radius*0.5, radius*0.5));

        radialGradient.setColorAt(0, QColor(255, 255, 255, 255));
        radialGradient.setColorAt(0.25, Qt::red);
        radialGradient.setColorAt(1, Qt::blue);
        p.fillRect(boundingRect, QBrush(radialGradient));
        viewport()->LoadBackgroundImage(ConvertToImage(imageBackground.copy()));
        m_switch = -1;
    }
    m_switch++;
}

//-----------------------------------------------------------------------------
// 
// ---
void Background::mousePressEvent(QMouseEvent* event)
{
    if ((event->buttons() & Qt::LeftButton) != 0)
        switchBackground();
}

int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Background");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;
    Background background;
    // Show window
    QtVision::setWindowPosition(background);
    background.show();
    return app.exec();
}
