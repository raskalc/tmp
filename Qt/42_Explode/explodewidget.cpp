#include "explodewidget.h"
#include "explodesimple.h"
#include <QFileDialog>
#include <QToolButton>
#include <QToolTip>
#include <QBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QLabel>
#include <qevent.h>

#include <attr_product.h>
#include <instance.h>
#include <conv_predefined.h>
#include <conv_model_exchange.h>
#include <conv_exchange_settings.h>
#include <vsn_postprocessing.h>
#include <qt_aboutscenewidget.h>

#include <last.h>

/* ExplodeWidget */
ExplodeWidget::ExplodeWidget(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_pModel(nullptr)
    , m_pSegmModel(nullptr)
    , m_pSceneGenerator(nullptr)
    , m_pExplodeSimple(new ExplodeSimple(this))
{
    QtVision::ProcessTypes ptTypes = QtVision::pt_Pan | QtVision::pt_Zoom | QtVision::pt_Rotate;
    QtVision::createProcessesCameraControls(graphicsEngine(), ptTypes);
}

ExplodeWidget::~ExplodeWidget()
{
    VSN_DELETE_AND_NULL(m_pExplodeSimple);
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0, -1.0, -1.0);
    pLight->SetDoubleSided(false);

    // Render Statistics
    setAboutSceneWidget(new QtVision::QtAboutSceneWidget(this));
    RenderStatistics::SetActivation(true);

    GlobalFlags::SetPixelCullingEnabled(true);

    GlobalFlags::SetFaceCulling(CullFaces::Back);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->SetPixelCullingSize(35);
    mainLight()->SetDoubleSided(false);
    graphicsView()->SetSmoothTransition(true);
}

QTabWidget* ExplodeWidget::createTabWidget()
{
    return m_pExplodeSimple->createTabWidget();
}

//-----------------------------------------------------------------------------
//
// ---
void ExplodeWidget::openModel()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    const QString lastUserPath;
    QStringList filters = QtVision::openSaveFilters();
    QString oneLineFilters = filters.join("\n");
#ifdef Q_OS_WIN
    const QStringList files = m_modelPath.empty()
        ? QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters)
        : QStringList(m_modelPath.c_str());
#else 
    const QStringList files = QFileDialog::getOpenFileNames(this, tr("Select Models"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    if (files.count() > 0)
    {
        if (files.size() == 1)
            setWindowTitle(QObject::tr("Explode Scene") + " - " + files[0] );
        else
            setWindowTitle(QObject::tr("Explode Scene"));

        if (files.count() > 1)
            emit setVisibleProgress(true);
        if (m_pSegmModel != nullptr)
        {
            pTopSegment->RemoveSegment(m_pSegmModel);
            VSN_DELETE_AND_NULL(m_pSegmModel);
        }

        if (m_pModel != nullptr)
            m_pModel.reset();
    }
    else
        return;

    if (m_pModel != nullptr)
        Q_ASSERT(false);

    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    loadFiles(files);
    createScene();
    setTabWidgetName(files);
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeWidget::loadFiles(const QStringList& files)
{
    m_pModel = new MbModel();
    emit setProgressRange(0, files.count());
    for (int i = 0, count = files.count(); i < count; ++i)
    {
        QString fileName = files.at(i);
        if (fileName.isEmpty())
            continue;

        MbModel model;
        ConvConvertorProperty3D convProperties;
        convProperties.enableAutostitch = true;
        convProperties.autostitchPrecision = Math::visualSag;
        convProperties.fileName = c3d::WToPathstring(fileName.toStdWString());
        if (c3d::ImportFromFile(model, c3d::WToPathstring(fileName.toStdWString()), &convProperties, nullptr) == cnv_Success)
        {
            for (MbModel::ItemIterator iter = model.Begin(), last = model.End(); iter != last; ++iter)
                m_pModel->AddItem(*(*iter));
        }
        emit buildProgress(i);
    }
    emit resetProgress();
    emit setVisibleProgress(false);
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeWidget::createScene()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    m_pSceneGenerator = new SceneGenerator();
    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &ExplodeWidget::slotFinishBuildRep);
    m_pSegmModel = m_pSceneGenerator->CreateSceneSegment(m_pModel, pTopSegment, false);
    m_pSceneGenerator->StartBuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
void ExplodeWidget::setTabWidgetName(const QStringList& files)
{
    if (files.empty())
        return;
//     std::string str = files.front().toStdString();
//     size_t pos = (str.rfind('/') != std::string::npos) ? str.rfind('/') : str.rfind('\\');
//     if ((pos != std::string::npos) && (pos + 1 < str.size()))
//         m_tabWidget->setTabText(0, str.substr(pos + 1).c_str());
}

//-----------------------------------------------------------------------------
// 
// ---
void ExplodeWidget::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    QApplication::restoreOverrideCursor();
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    m_pExplodeSimple->init(m_pSegmModel);
}

//-----------------------------------------------------------------------------
// 
// ---
// void ExplodeWidget::onSliderLevelMoved(const int value)
// {
//     QToolTip::showText(QCursor::pos(), QString("%1").arg(value), nullptr);
// }
