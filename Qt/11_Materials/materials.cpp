#include "materials.h"
#include <QColorDialog>
#include <QStyleOption>
#include <QPainter>
#include <QFile>
#include <last.h>


/* MaterialsWidget */
MaterialsWidget::MaterialsWidget()
    : m_pModel(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
{
    QFile file(":/res/materials.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray byteData = file.readAll();
    if (m_pModel = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length()))
    {
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
        m_pSceneGenerator->CreateSceneSegment(m_pModel, pTopSegment);
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &MaterialsWidget::slotFinishBuildRep);
        m_pSceneGenerator->StartBuildGeometry();
    }
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
MaterialsWidget::~MaterialsWidget()
{
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
// 
// ---
void MaterialsWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 500.0));
    mainLight()->SetPosition(100.0, 100.0, 100.0);
    mainLight()->SetDoubleSided(false);

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(-100.0, -1.0, -1.0);
    pLight->SetDiffuseColor(Color(0.2f, 0.2f, 0.2f, 1.0f));
    pLight->SetDoubleSided(false);
}

//-----------------------------------------------------------------------------
// 
// ---
void MaterialsWidget::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    emit sceneLoaded();
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
PropertiesView::PropertiesView(QtVision::QtOpenGLSceneWidget* pGLWidget, QWidget* parent)
    : QWidget(parent)
    , m_pGLWidget(pGLWidget)
    , m_pMaterial(nullptr)
    , m_color(Qt::black)
    , m_ambient(60)
    , m_diffuse(70)
    , m_specularity(100)
    , m_shininess(80)
    , m_transparency(0)
    , m_emission(15)
{
    m_pPropsForm.setupUi(this);
    connect(m_pGLWidget, SIGNAL(sceneLoaded()), this, SLOT(initParams()));
    m_pPropsForm.colorButton->installEventFilter(this);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::initParams()
{
    std::shared_ptr<SceneContent> pSceneContent = m_pGLWidget->sceneContent();
    Q_ASSERT(pSceneContent != nullptr);
    std::set<Material*> set = pSceneContent->GetMaterials();
    Q_ASSERT(set.size() == 1);
    std::set<Material*>::iterator it = set.begin();
    Q_ASSERT(it != set.end());
    m_pMaterial = *it;
    Color clrSrc = m_pMaterial->GetDiffuse();
    m_color = QColor(clrSrc.GetRed(), clrSrc.GetGreen(), clrSrc.GetBlue());
    m_pPropsForm.colorButton->update();

    connect(m_pPropsForm.colorButton, SIGNAL(released()), this, SLOT(colorChanged()));
    connect(m_pPropsForm.ambientSlider, SIGNAL(valueChanged(int)), this, SLOT(ambientChanged(int)));
    connect(m_pPropsForm.diffuseSlider, SIGNAL(valueChanged(int)), this, SLOT(diffuseChanged(int)));
    connect(m_pPropsForm.specularitySlider, SIGNAL(valueChanged(int)), this, SLOT(specularityChanged(int)));
    connect(m_pPropsForm.emissionSlider, SIGNAL(valueChanged(int)), this, SLOT(emissionChanged(int)));
    connect(m_pPropsForm.shininessSlider, SIGNAL(valueChanged(int)), this, SLOT(shininessChanged(int)));
    connect(m_pPropsForm.transparencySlider, SIGNAL(valueChanged(int)), this, SLOT(transparencyChanged(int)));
    Object::Connect(m_pMaterial, &Material::signalMaterialModified, this, &PropertiesView::updateMaterialChanged);

    m_pPropsForm.ambientSlider->setValue(m_ambient);
    m_pPropsForm.diffuseSlider->setValue(m_diffuse);
    m_pPropsForm.specularitySlider->setValue(m_specularity);
    m_pPropsForm.emissionSlider->setValue(m_emission);
    m_pPropsForm.shininessSlider->setValue(m_shininess);
    m_pPropsForm.transparencySlider->setValue(m_transparency);

}

//-----------------------------------------------------------------------------
// 
// ---
Color PropertiesView::convertToColor(float value)
{
    Color clr;
    clr.SetRedF(m_color.redF() * value);
    clr.SetGreenF(m_color.greenF() * value);
    clr.SetBlueF(m_color.blueF() * value);
    return clr;
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::colorChanged()
{
    QColor newCol = QColorDialog::getColor(m_color, this);
    if (newCol.isValid() && newCol != m_color)
    {
        m_color = newCol;
        m_pMaterial->SetDiffuse(Color(newCol.red(), newCol.green(), newCol.blue()));
        m_pPropsForm.colorButton->update();
        ambientChanged();
        diffuseChanged();
        specularityChanged();
        emissionChanged();
        shininessChanged();
        transparencyChanged();
        m_pGLWidget->update();
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::ambientChanged(int val)
{
    m_ambient = val != -1 ? val : m_ambient;
    m_pMaterial->SetAmbient(convertToColor(static_cast<float>(m_ambient) / 100.0f));
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::diffuseChanged(int val)
{
    m_diffuse = val != -1 ? val : m_diffuse;
    m_pMaterial->SetDiffuse(convertToColor(static_cast<float>(m_diffuse) / 100.0f));
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::specularityChanged(int val)
{
    m_specularity = val != -1 ? val : m_specularity;
    m_pMaterial->SetSpecular(convertToColor(static_cast<float>(m_specularity) / 100.0f));
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::emissionChanged(int val)
{
    m_emission = val != -1 ? val : m_emission;
    m_pMaterial->SetEmission(convertToColor(static_cast<float>(m_emission) / 100.0f));
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::shininessChanged(int val)
{
    m_shininess = val != -1 ? val : m_shininess;
    m_pMaterial->SetShininess((static_cast<float>(m_shininess) * 128.0f) / 100.0f);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::transparencyChanged(int val)
{
    m_transparency = val != -1 ? val : m_transparency;
    m_pMaterial->SetOpacity((100.0 - static_cast<float>(m_transparency)) / 100.0f);
}

void PropertiesView::updateMaterialChanged(const Material& mat)
{
    Q_UNUSED(mat);
    m_pGLWidget->update();
}

//-----------------------------------------------------------------------------
// 
// ---
bool PropertiesView::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == m_pPropsForm.colorButton && event->type() == QEvent::Paint)
    {
        if (QPushButton* clrButton = qobject_cast<QPushButton*>(obj))
        {
            QPainter p(clrButton);
            QStyleOptionButton option;
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
            option.init(clrButton);
#else
            option.initFrom(clrButton);
#endif
            option.rect = clrButton->rect();
            clrButton->style()->drawControl(QStyle::CE_PushButton, &option, &p, clrButton);
            p.fillRect(option.rect.adjusted(8, 8, -8, -8), m_color);
            p.drawRect(option.rect.adjusted(8, 8, -8, -8));
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}
