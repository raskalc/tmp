#include "replacerep.h"

#include <QFileDialog>
#include <QMessageBox>
#include <vsn_fontregistry.h>
#include <last.h>

enum { REP_SPHERE, REP_BOX };

// ---
void ModelSwitcher::initScene()
{
    SceneSegment* pTopSegment = m_pGLWidget->sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    m_pSceneSegment = new SceneSegment(pTopSegment);
    GeometryRep* boxRep = GeometryFactory::Instance()->CreateBox(10.0, 10.0, 10.0);
    m_pSceneSegment->SetRepresentation(boxRep);
    m_currentRep = REP_BOX;
    m_pGLWidget->viewport()->ZoomToFit(m_pGLWidget->sceneContent()->GetBoundingBox());
}

//-----------------------------------------------------------------------------
//
// ---
void ModelSwitcher::initControls()
{
    m_buttonInfo = new QCommandLinkButton;
    m_buttonInfo->setText(QStringLiteral("C3D Vision"));
    m_buttonInfo->setDescription(QString::fromLatin1("Replace representation in segment."));
    m_buttonInfo->setIconSize(QSize(0, 0));
    QObject::connect(m_buttonInfo, &QPushButton::clicked, m_pGLWidget, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    m_buttonChangeRep = new QPushButton;
    m_layout = new QVBoxLayout;
    m_layout->addWidget(m_buttonInfo);
    m_layout->addWidget(m_buttonChangeRep);

    connect(m_buttonChangeRep, SIGNAL(clicked()), SLOT(changeRep()));
    updateButtonText();
}

//-----------------------------------------------------------------------------
//
// ---
void ModelSwitcher::changeRep()
{
    // Change scene segment representation
    if (m_currentRep == REP_SPHERE)
    {
        GeometryRep* boxRep = GeometryFactory::Instance()->CreateBox(10.0, 10.0, 10.0);
        m_pSceneSegment->SetRepresentation(boxRep);
        m_currentRep = REP_BOX;
    }
    else
    {
        GeometryRep* sphereRep = GeometryFactory::Instance()->CreateSphere(10.0);
        m_pSceneSegment->SetRepresentation(sphereRep);
        m_currentRep = REP_SPHERE;
    }

    updateButtonText();
    m_pGLWidget->viewport()->ZoomToFit(m_pGLWidget->sceneContent()->GetBoundingBox());
    m_pGLWidget->update();
}

// ---
void ModelSwitcher::updateButtonText()
{
    QString strBox = QObject::tr("Replace with a box");
    QString strSphere = QObject::tr("Replace with a sphere");
    QFontMetrics fm(m_buttonChangeRep->font());
    int width = fm.boundingRect(strBox).width();
    width = qMax(width, fm.boundingRect(strSphere).width());
    width += fm.boundingRect("x").width() * 4;

    if (m_currentRep == REP_SPHERE)
        m_buttonChangeRep->setText(strBox);
    else
        m_buttonChangeRep->setText(strSphere);

    m_buttonChangeRep->setMinimumWidth(width);
    m_buttonChangeRep->setMaximumWidth(width);
}


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Replace Rep");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    QWidget widget;
    QtVision::QtOpenGLSceneWidget* sceneWidget = new QtVision::QtOpenGLSceneWidget();
    sceneWidget->viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    QtVision::createProcessesCameraControls(sceneWidget->graphicsEngine());

    ModelSwitcher* properties = new ModelSwitcher(&widget, sceneWidget);
    properties->initScene();
    properties->initControls();

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QLayout* propertiesLayout = properties->getLayout();
    propertiesLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(sceneWidget, 1);
    hLayout->addLayout(propertiesLayout);
    widget.setWindowTitle(QStringLiteral("Replace Rep"));

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
