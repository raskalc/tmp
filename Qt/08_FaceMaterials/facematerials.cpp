#include "facematerials.h"
#include <QColorDialog>
#include <QStyleOption>
#include <QPainter>
#include <QFile>
#include <last.h>

/// create vision image from Qimage
static inline Image ConvertToImage(QImage&& image)
{
    /// convert to vision image
    Image::Format format = Image::Format::UINT32;
    image = image.convertToFormat(QImage::Format_RGBA8888);
    image = image.mirrored();
    image = image.rgbSwapped();

    Image result;
    result.Init(image.width(), image.height(), format, (const unsigned char*)image.bits());
    return result;
}

// ---
static MbTopologyItem* findTopologyByHash(const MbSolid* solid, uint32 primitiveId, ObjectType typeObject)
{
    RPArray<MbTopologyItem> items;
    if (typeObject == ObjectType::Face)
        solid->GetFaces(items);
    for (MbTopologyItem* curItem : items)
    {
        if (curItem->GetName().Hash() == primitiveId)
            return curItem;
    }
    return nullptr;
}


/* FaceMaterialsWidget */
FaceMaterialsWidget::FaceMaterialsWidget()
    : m_pModel(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_ptrSelectManager(std::make_shared<SelectionManager>())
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
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &FaceMaterialsWidget::slotFinishBuildRep);
        m_pSceneGenerator->StartBuildGeometry();
    }
    QtVision::createProcessesCameraControls(graphicsEngine(), { QtVision::pt_Rotate | QtVision::pt_Pan | QtVision::pt_Zoom });
}

//-----------------------------------------------------------------------------
// 
// ---
FaceMaterialsWidget::~FaceMaterialsWidget()
{
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
// 
// ---
void FaceMaterialsWidget::initializeGL()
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

    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(objectPickSelection());
    m_ptrSelectManager->SetDynamicHighlighting(true);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &FaceMaterialsWidget::slotItemSelectModified);
}

//-----------------------------------------------------------------------------
// 
// ---
void FaceMaterialsWidget::applyMaterial()
{
    bool bBlockSignals = m_ptrSelectManager->SetBlockSignals(true);
    m_ptrSelectManager->UnselectAll();
    m_ptrSelectManager->SetBlockSignals(bBlockSignals);
    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    emit enabledChanged(lstItem.size() > 0);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void FaceMaterialsWidget::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    emit sceneLoaded();
    slotItemSelectModified();
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void FaceMaterialsWidget::slotItemSelectModified()
{
    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        if (InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(*it))
        {
            emit selectionChanged(m_pModel, *item);
            break;
        }
    }
    emit enabledChanged(lstItem.size() > 0);
}

/* ViewLuminary */
ViewLuminary::ViewLuminary(QWidget* pParent)
    : QtVision::QtOpenGLSceneWidget(pParent)
    , m_pSegment(nullptr)
{
}

//-----------------------------------------------------------------------------
// 
// ---
void ViewLuminary::SetMaterial(Material* pMaterial)
{
    if (m_pSegment == nullptr)
        return;
    if (GeometryRep * pGeometryRep = dynamic_cast<GeometryRep*>(m_pSegment->GetRepresentation()))
    {
        const ObjectList<Geometry*>& geomList = pGeometryRep->GetGeomList();
        for (auto it = geomList.cbegin(); it != geomList.cend(); ++it)
        {
            MeshGeometry* pGeometry = static_cast<MeshGeometry*>(*it);
            VSN_ASSERT(pGeometry != nullptr);
            if (Material * pMaterialGeom = pGeometry->GetHeadMaterial())
            {
                pMaterialGeom->CopyFrom(*pMaterial);
                update();
                break;
            }
        }
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void ViewLuminary::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->LoadBackgroundImage(ConvertToImage(QImage(":/res/dummy.png")));
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 500.0));
    mainLight()->SetPosition(100.0, 100.0, 100.0);
    mainLight()->SetDoubleSided(false);
    OrientationMarker* pMarker = graphicsView()->GetOrientationMarker();
    pMarker->SetVisible(false);

    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    m_pSegment = new SceneSegment(GeometryFactory::Instance()->CreateSphere(1.5f, 15.0f), pTopSegment);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
}

//-----------------------------------------------------------------------------
// PropertiesView
// ---
PropertiesView::PropertiesView(QtVision::QtOpenGLSceneWidget* pGLWidget, QWidget* parent)
    : QWidget(parent)
    , m_pGLWidget(pGLWidget)
    , m_pModel(nullptr)
    , m_pCurrentItem(nullptr)
    , m_pMaterial(new Material())
    , m_pCurrentMaterial(nullptr)
    , m_pLuminary(new ViewLuminary(this))
    , m_pApplyButton(nullptr)
    , m_color(Qt::black)
    , m_coefficient()
{
    m_pPropsForm.setupUi(this);
    connect(m_pGLWidget, SIGNAL(sceneLoaded()), this, SLOT(initParams()));
    m_pPropsForm.colorButton->installEventFilter(this);

    m_pPropsForm.colorButton->setMaximumSize(QSize(16777215, 40));
    m_pPropsForm.colorButton->setMinimumSize(QSize(16777215, 40));

    int height = m_pPropsForm.colorButton->sizeHint().height();
    QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    m_pLuminary->setSizePolicy(sizePolicy);
    m_pLuminary->setMaximumSize(QSize(height * 6, height * 6));
    m_pLuminary->setMinimumSize(QSize(height * 6, height * 6));
    m_pPropsForm.verticalLayout->addWidget(m_pLuminary, 0, Qt::AlignCenter);

    m_pApplyButton = new QPushButton(tr("Apply"), this);
    m_pApplyButton->setObjectName(QString::fromUtf8("applyButton"));
    QSizePolicy sizePolicyButton(QSizePolicy::Minimum, QSizePolicy::Expanding);
    sizePolicyButton.setHorizontalStretch(0);
    sizePolicyButton.setVerticalStretch(0);
    sizePolicyButton.setHeightForWidth(m_pApplyButton->sizePolicy().hasHeightForWidth());
    m_pApplyButton->setSizePolicy(sizePolicyButton);
    m_pApplyButton->setMaximumSize(QSize(16777215, 40));
    m_pApplyButton->setMinimumSize(QSize(16777215, 40));

    m_pPropsForm.verticalLayout->addWidget(m_pApplyButton);
}

//-----------------------------------------------------------------------------
// 
// ---
PropertiesView::~PropertiesView()
{
    VSN_DELETE_AND_NULL(m_pMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::initParams()
{
    connect(m_pPropsForm.colorButton, SIGNAL(released()), this, SLOT(colorChanged()));
    connect(m_pPropsForm.ambientSlider, SIGNAL(valueChanged(int)), this, SLOT(ambientChanged(int)));
    connect(m_pPropsForm.diffuseSlider, SIGNAL(valueChanged(int)), this, SLOT(diffuseChanged(int)));
    connect(m_pPropsForm.specularitySlider, SIGNAL(valueChanged(int)), this, SLOT(specularityChanged(int)));
    connect(m_pPropsForm.emissionSlider, SIGNAL(valueChanged(int)), this, SLOT(emissionChanged(int)));
    connect(m_pPropsForm.shininessSlider, SIGNAL(valueChanged(int)), this, SLOT(shininessChanged(int)));
    connect(m_pPropsForm.transparencySlider, SIGNAL(valueChanged(int)), this, SLOT(transparencyChanged(int)));
    connect(m_pApplyButton, SIGNAL(released()), this, SLOT(applyPress()));
    m_pApplyButton->setEnabled(false);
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
void PropertiesView::setFaceMaterial()
{
    if (m_pCurrentItem == nullptr || m_pModel == nullptr)
        return;
    if (const SceneSegment* pSegment = m_pCurrentItem->GetSceneSegment())
    {
        if (MathRepresentation* pRep = vobject_cast<MathRepresentation*>(pSegment->GetRepresentation()))
        {
            if (MathGeometry* pGeometry = vobject_cast<MathGeometry*>(pRep->GetGeomAt(0)))
            {
                MbPath path = m_pCurrentItem->GetMathPath();
                MbMatrix3D mx;
                const MbSolid* pSolid = dynamic_cast<const MbSolid*>(m_pModel->GetItemByPath(path, mx));
                if (pSolid != nullptr)
                {
                    uint32 id = m_pCurrentItem->GetMathPrimitive();
                    if (id != c3d::UNDEFINED_SNAME)
                    {
                        if (MbTopologyItem* pTopologyItem = findTopologyByHash(pSolid, 
                            m_pCurrentItem->GetMathPrimitive(), m_pCurrentItem->GetType()))
                        {
                            MbVisual* pVisual = static_cast<MbVisual*>(pTopologyItem->SetSimpleAttribute(at_Visual));
                            if (pVisual == nullptr)
                                pVisual = new MbVisual();

                            Color clr = m_pMaterial->GetAmbient();
                            pVisual->SetAmbient(MbRGBA(clr.GetRedF(), clr.GetGreenF(), clr.GetBlueF()));

                            clr = m_pMaterial->GetDiffuse();
                            pVisual->SetDiffuse(MbRGBA(clr.GetRedF(), clr.GetGreenF(), clr.GetBlueF()));

                            clr = m_pMaterial->GetSpecular();
                            pVisual->SetSpecularity(MbRGBA(clr.GetRedF(), clr.GetGreenF(), clr.GetBlueF()));

                            clr = m_pMaterial->GetEmission();
                            pVisual->SetEmission(MbRGBA(clr.GetRedF(), clr.GetGreenF(), clr.GetBlueF()));

                            float value  = m_pMaterial->GetShininess();
                            pVisual->SetShininessInt(value);

                            value = m_pMaterial->GetOpacity();
                            pVisual->SetOpacity(value);

                            pTopologyItem->AddAttribute(pVisual);
                            pGeometry->SetBuildType(CommandType::Synchronous);
                            pRep->RebuildGeometry();
                        }
                    }
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::updateWidgetsValue()
{
    if (m_pMaterial == nullptr)
        return;
    Color clrSrc = m_pMaterial->GetDiffuse();
    m_color = QColor(clrSrc.GetRed(), clrSrc.GetGreen(), clrSrc.GetBlue());
    m_pPropsForm.colorButton->update();

    m_pPropsForm.ambientSlider->setValue(m_coefficient.m_ambient);
    m_pPropsForm.diffuseSlider->setValue(m_coefficient.m_diffuse);
    m_pPropsForm.specularitySlider->setValue(m_coefficient.m_specularity);
    m_pPropsForm.emissionSlider->setValue(m_coefficient.m_emission);
    m_pPropsForm.shininessSlider->setValue(m_coefficient.m_shininess);
    m_pPropsForm.transparencySlider->setValue(m_coefficient.m_transparency);
    m_pLuminary->SetMaterial(m_pMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::selectionChanged(MbModel* pModel, InstSelectionItem& item)
{
    m_pModel = pModel;
    m_pCurrentItem = &item;
    m_pCurrentMaterial = nullptr;
    const SceneSegment* pSegment = item.GetSceneSegment();
    if (pSegment != nullptr)
    {
        uint primId = item.GetPrimitiveId();
        std::set<Material*> set = pSegment->GetMaterials();
        if (set.size() == 1)
            m_pCurrentMaterial = *set.begin();
        else
        {
            if (MathRepresentation* pRep = vobject_cast<MathRepresentation*>(pSegment->GetRepresentation()))
            {
                if (MathGeometry* pGeometry = vobject_cast<MathGeometry*>(pRep->GetGeomAt(0)))
                    m_pCurrentMaterial = pGeometry->GetMaterialPrimitiveById(primId);
            }
        }
        updateWidgetsValue();
    }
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
        m_pPropsForm.colorButton->update();
        m_pMaterial->SetDiffuse(Color(newCol.red(), newCol.green(), newCol.blue()));
        m_pLuminary->SetMaterial(m_pMaterial);
        m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::applyPress()
{
    setFaceMaterial();
    m_pApplyButton->setEnabled(false);
    emit applyMaterial();
    m_pMaterial->CopyFrom(Material::GetDefaultMaterial());
    m_coefficient = m_defaultCoefficient;
    m_pLuminary->SetMaterial(m_pMaterial);
    updateWidgetsValue();
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::ambientChanged(int val)
{
    m_coefficient.m_ambient = val != -1 ? val : m_coefficient.m_ambient;
    m_pMaterial->SetAmbient(convertToColor(static_cast<float>(m_coefficient.m_ambient) / 100.0f));
    m_pLuminary->SetMaterial(m_pMaterial);
    m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::diffuseChanged(int val)
{
    m_coefficient.m_diffuse = val != -1 ? val : m_coefficient.m_diffuse;
    m_pMaterial->SetDiffuse(convertToColor(static_cast<float>(m_coefficient.m_diffuse) / 100.0f));
    m_pLuminary->SetMaterial(m_pMaterial);
    m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::specularityChanged(int val)
{
    m_coefficient.m_specularity = val != -1 ? val : m_coefficient.m_specularity;
    m_pMaterial->SetSpecular(convertToColor(static_cast<float>(m_coefficient.m_specularity) / 100.0f));
    m_pLuminary->SetMaterial(m_pMaterial);
    m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::emissionChanged(int val)
{
    m_coefficient.m_emission = val != -1 ? val : m_coefficient.m_emission;
    m_pMaterial->SetEmission(convertToColor(static_cast<float>(m_coefficient.m_emission) / 100.0f));
    m_pLuminary->SetMaterial(m_pMaterial);
    m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::shininessChanged(int val)
{
    m_coefficient.m_shininess = val != -1 ? val : m_coefficient.m_shininess;
    m_pMaterial->SetShininess((static_cast<float>(m_coefficient.m_shininess) * 128.0f) / 100.0f);
    m_pLuminary->SetMaterial(m_pMaterial);
    m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
}

//-----------------------------------------------------------------------------
// 
// ---
void PropertiesView::transparencyChanged(int val)
{
    m_coefficient.m_transparency = val != -1 ? val : m_coefficient.m_transparency;
    m_pMaterial->SetOpacity((1.0f - (static_cast<float>(m_coefficient.m_transparency)) / 100.0f));
    m_pLuminary->SetMaterial(m_pMaterial);
    m_pApplyButton->setEnabled(m_pMaterial != m_pCurrentMaterial);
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
            QColor clr = m_color;
            if (!(option.state & QStyle::State_Enabled))
                clr = option.palette.color(QPalette::Disabled, QPalette::Button);
            p.fillRect(option.rect.adjusted(8, 8, -8, -8), clr);
            p.drawRect(option.rect.adjusted(8, 8, -8, -8));
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}


