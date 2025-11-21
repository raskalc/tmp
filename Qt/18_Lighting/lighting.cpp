#include "lighting.h"

#include <vsn_geomsamples.h>
#include <vsn_sphererep.h>
#include <vsn_texture2d.h>
#include <iostream>
#include <QColorDialog>
#include <qlogging.h>
#include <qpainter.h>
#include <last.h>

static int RoleLight = 1 + Qt::UserRole;
Q_DECLARE_METATYPE(Light*)

/// create vision image from Qimage
static inline Image ConvertToImage(QImage && image)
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

//-----------------------------------------------------------------------------
// 
// ---
ProcessLight::ProcessLight(Light* pLight,GraphicsScene* pScene,Node* owner)
    : MoveWidgetProcess(nullptr,owner)
    , m_pScene(pScene)
    , m_pLight(pLight)
{  
    InitWidget();
}


//-----------------------------------------------------------------------------
// 
// ---
ProcessLight::~ProcessLight()
{
}

//-----------------------------------------------------------------------------
//
// ---
void ProcessLight::setLight(Light* pLight)
{
    if (!pLight) return;
    if (m_pLight != pLight)
    {
        m_pLight = pLight;
        InitWidget();
    }
    Point3DF pnt = m_pLight->GetPosition();
    emit valueXMainLightChanged(String((float)pnt.x).c_str());
    emit valueYMainLightChanged(String((float)pnt.y).c_str());
    emit valueZMainLightChanged(String((float)pnt.z).c_str());

    emit valueAMainLightChanged(String((float)m_fAngel1).c_str());
    emit valueBMainLightChanged(String((float)m_fAngel2).c_str());
}

//-----------------------------------------------------------------------------
// 
// ---
void ProcessLight::EvStart(const WidgetEvent & ev)
{
    if (m_pLight->IsStaticLight())
    {
        MoveWidgetProcess::EvStart(ev);
        SceneWidget& sceneWidget = static_cast<SceneWidget&>(ev.widget);
        Point3DF pnt = sceneWidget.GetOrigin();
        emit valueXMainLightChanged(String((float)pnt.x).c_str());
        emit valueYMainLightChanged(String((float)pnt.y).c_str());
        emit valueZMainLightChanged(String((float)pnt.z).c_str());
        emit valueAMainLightChanged(String((float)m_fAngel1).c_str());
        emit valueBMainLightChanged(String((float)m_fAngel2).c_str());
        m_pLight->SetPosition(pnt);
        InitRotateWidget(true);
    }
    else
    {
        ViewWidget& viewWidget = static_cast<ViewWidget&>(ev.widget);
        m_touchPoint = { ev.screenPoint.GetX() -  viewWidget.GetLeftMargin(), ev.screenPoint.GetY() -  viewWidget.GetTopMargin()};
    }

}
//-----------------------------------------------------------------------------
// 
// ---
void ProcessLight::EvMove(const WidgetEvent& ev)
{
    Point3DF pnt;
    if (m_pLight->IsStaticLight())
    {
        MoveWidgetProcess::EvMove(ev);
        SceneWidget& sceneWidget = static_cast<SceneWidget&>(ev.widget);
        pnt = sceneWidget.GetOrigin();
        m_pLight->SetPosition(pnt);
        InitRotateWidget(true);
    }
    else
    {
        ViewWidget& viewWidget = static_cast<ViewWidget&>(ev.widget);
        int left = std::max(0, ev.screenPoint.GetX() - m_touchPoint.GetX());
        int top = std::max(0, ev.screenPoint.GetY() - m_touchPoint.GetY());
        viewWidget.SetMargin(left, top);
        m_pScene->GetViewport()->ConvertScreenPointToParallelScreenPlane(PointF(ev.screenPoint.GetX(), ev.screenPoint.GetY()), m_pLight->GetPosition(), pnt);
        m_pLight->SetPosition(pnt);
    }
    emit valueXMainLightChanged(String((float)pnt.x).c_str());
    emit valueYMainLightChanged(String((float)pnt.y).c_str());
    emit valueZMainLightChanged(String((float)pnt.z).c_str());
    emit valueAMainLightChanged(String((float)m_fAngel1).c_str());
    emit valueBMainLightChanged(String((float)m_fAngel2).c_str());
}

//-----------------------------------------------------------------------------
// 
// ---
void ProcessLight::InitRotateWidget(bool bAngel)
{
    if (SceneWidget* sceneWidget = dynamic_cast<SceneWidget*>(m_pWidgetLight.get()))
    {
        Point3DF pnt = sceneWidget->GetOrigin();
        MbPlacement3D place = MbPlacement3D::global;
        double x, y;
        place.PointProjection(pnt, x, y);
        MbVector vector(x, y);
        MbVector3D vector3d(x, y, 0);
        float fAngel1 = -M_PI_2 + vector.DirectionAngle();
        MbVector3D vLight(pnt.x,pnt.y,pnt.z);
        float fAngel2 = vector3d.Angle(vLight);

        if (vLight.Angle(Vector3DF::zAxis) > M_PI_2)fAngel2 = -fAngel2;

        Matrix3DF matr = sceneWidget->GetTransform();
        matr.SetOrigin(Point3DF());
        if (bAngel)
        {
            matr.Rotate(matr.GetAxisX(), -m_fAngel2);
            matr.Rotate(matr.GetAxisZ(), -m_fAngel1);
        }
        matr.Rotate(matr.GetAxisZ(), fAngel1);
        matr.Rotate(matr.GetAxisX(), fAngel2);
        matr.SetOrigin(m_pLight->GetPosition());
        sceneWidget->Init(matr);

        m_fAngel1 = fAngel1;
        m_fAngel2 = fAngel2;
    }
}


//-----------------------------------------------------------------------------
// 
// ---
void ProcessLight::InitWidget()
{
    Point3DF pntOrg = m_pLight->GetPosition();

    bool bStatic = m_pLight->IsStaticLight();

    std::shared_ptr<Widget3DModelLight> ptrModel = std::make_shared<Widget3DModelLight>(bStatic);
    Point3DF pnt1(0, -20, 0); Point3DF pnt2(0, 20, 0);
    ptrModel->AddSphere(0, { 0,-20, 0 }, 20, Color(255, 255, 0));
    if (!bStatic)
    {
        m_pWidgetLight.reset(new VSN::ViewWidget(ptrModel, *m_pScene->GetViewport()));
        ViewWidget* pWidget = dynamic_cast<ViewWidget*>(m_pWidgetLight.get());
        m_pScene->GetViewport()->WorldPointToScreenPoint(pntOrg, pntOrg);
        pWidget->SetMargin(pntOrg.x - pWidget->GetWidth() / 2, pntOrg.y - pWidget->GetHeight() / 2);
        pWidget->SetHighlightEnable(false);
    }
    else
    {
        ptrModel->AddCylinder(0, pnt1, pnt2, 10, Color(195, 195, 195));
        m_pWidgetLight.reset(new VSN::SceneWidget(m_pScene, ptrModel, pntOrg));
        InitRotateWidget(false);
        SceneWidget* pWidget = dynamic_cast<SceneWidget*>(m_pWidgetLight.get());
        pWidget->SetHighlightEnable(false);
        this->SetLocator(new ModelCoordLocator(this));
    }
    m_pWidgetLight->AssignProcess(0, this);
}

//-----------------------------------------------------------------------------
// 
// ---
Lighting::Lighting(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_pCurrentLight(nullptr)
    , m_pAmbientLabel(nullptr)
    , m_pDiffuseLabel(nullptr)
    , m_pSpecularLabel(nullptr)
{
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
Lighting::~Lighting()
{
    m_lightAndCheckBox.clear();
    VSN_DELETE_AND_NULL(m_contrLight);
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setAmbientLabel(QLabel* pAmbientLabel)
{
    m_pAmbientLabel = pAmbientLabel;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setDiffuseLabel(QLabel* pDiffuseLabel)
{
    m_pDiffuseLabel = pDiffuseLabel;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setSpecularLabel(QLabel* pSpecularLabel)
{
    m_pSpecularLabel = pSpecularLabel;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setGroupIntensityWidget(QWidget* pGroupIntensityWidget)
{
    m_pGroupIntensityWidget = pGroupIntensityWidget;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setGroupSpotWidget(QWidget* pGroupSpotWidget)
{
    m_pGroupSpotWidget = pGroupSpotWidget;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setComboBox(QComboBox* pComboBox)
{
    m_pComboBox = pComboBox;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::setLuminariesTable(QTableWidget* pLuminariesTable)
{
    m_pLuminariesTable = pLuminariesTable;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::createScene()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    SceneSegment* pSegment = new SceneSegment(GeometryFactory::Instance()->CreateRectangle(1024.0, 1024.0), pTopSegment);
    const auto rectangleMaterial = (*pSegment->GetMaterials().begin());
    rectangleMaterial->SetTexture(new Texture2D(ConvertToImage(QImage(":/res/dummy.png"))));
    rectangleMaterial->ExcludeFromLighting();
    Matrix3DF relativeMatrix; relativeMatrix.Rotate(Vector3DF(1.f, 0.f, 0.f), -M_PI_2);  relativeMatrix.Move(Vector3DF(0, -70, 0));
    pSegment->GetTransform().SetMatrix(relativeMatrix);

    GeometryRep* pRep = GeometryFactory::Instance()->CreateBox(100.0, 100, 100);
    pSegment = new SceneSegment(pRep, pTopSegment);
    pSegment->SetColorPresentationMaterial(Color(255, 0, 0));

    pRep = GeometryFactory::Instance()->CreateSphere(50.0);
    pSegment = new SceneSegment(pRep, pTopSegment);
    pSegment->SetColorPresentationMaterial(Color(0, 255, 0));
    Matrix3DF relativeSphereMatrix1; relativeSphereMatrix1.Move(Vector3DF(150, 0, 0));
    pSegment->GetTransform().SetMatrix(relativeSphereMatrix1);

    pRep = GeometryFactory::Instance()->CreateCylinder(50.0,100);
    pSegment = new SceneSegment(pRep, pTopSegment);
    pSegment->SetColorPresentationMaterial(Color(0, 0, 255));
    Matrix3DF relativeSphereMatrix2; relativeSphereMatrix2.Move(Vector3DF(-150, 0, -50));
    pSegment->GetTransform().SetMatrix(relativeSphereMatrix2);

    pRep = GeometryFactory::Instance()->CreateTorus(32,25);
    pSegment = new SceneSegment(pRep, pTopSegment);
    pSegment->SetColorPresentationMaterial(Color(160, 160, 160));
    Matrix3DF relativeSphereMatrix3; relativeSphereMatrix3.Move(Vector3DF(0, 0, 150));
    pSegment->GetTransform().SetMatrix(relativeSphereMatrix3);
}

//-----------------------------------------------------------------------------
// 
// ---
bool Lighting::canCreateLight() const
{
    return graphicsScene()->GetExtraLights().size() + 1 < Light::GetLightMaxCount();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::createColorImage(QLabel* pLabel, Color clr)
{
    if (!pLabel) return;
    QImage imageBackground = QImage(24, 24, QImage::Format_ARGB32_Premultiplied);
    QPainter paint(&imageBackground);
    paint.fillRect(0, 0, 24, 24, QColor(clr.GetRed(), clr.GetGreen(), clr.GetBlue()));
    pLabel->setPixmap(QPixmap::fromImage(imageBackground));
}

//-----------------------------------------------------------------------------
// 
// ---
QWidget* Lighting::createCheckBoxWidget(Light* pLight)
{
    QWidget* checkBoxWidget = new QWidget();
    QCheckBox* checkBox = new QCheckBox();
    QHBoxLayout *layoutCheckBox = new QHBoxLayout(checkBoxWidget);
    layoutCheckBox->addWidget(checkBox);
    layoutCheckBox->setAlignment(Qt::AlignCenter);
    layoutCheckBox->setContentsMargins(0,0,0,0);
    checkBox->setChecked(pLight->IsLightEnabled());
    QObject::connect(checkBox, SIGNAL(clicked(bool)), this, SLOT(enabledLight(bool)));

    m_lightAndCheckBox[checkBox] = pLight;

    return checkBoxWidget;
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::lightSelectionChanged()
{
    QList<QTableWidgetItem*> lstItem = m_pLuminariesTable->selectedItems();
    if (lstItem.count() > 0)
    {
        QTableWidgetItem* pItem = lstItem.at(0);
        m_pCurrentLight = pItem->data(RoleLight).value<Light*>();
        if(m_contrLight)
            m_contrLight->setLight(m_pCurrentLight);
        emit setEnabledDestroy(mainLight() != m_pCurrentLight);
        emit setEnabledCreate(canCreateLight());
        emit setEnabledLight(m_pCurrentLight->IsLightEnabled());
        int lightTypeIndex = static_cast<int>(m_pCurrentLight->GetType());
        emit setTypeLight(lightTypeIndex);
        emit setCheckStatic(m_pCurrentLight->IsStaticLight());
        createColorImage(m_pAmbientLabel, m_pCurrentLight->GetAmbientColor());
        createColorImage(m_pDiffuseLabel, m_pCurrentLight->GetDiffuseColor());
        createColorImage(m_pSpecularLabel,m_pCurrentLight->GetSpecularColor());

        m_pGroupIntensityWidget->setEnabled(false);
        m_pGroupSpotWidget->setEnabled(false);
        switch (lightTypeIndex)
        {
        case 0:
            m_pGroupIntensityWidget->setEnabled(true);
            break;
        case 2:
            m_pGroupIntensityWidget->setEnabled(true);
            m_pGroupSpotWidget->setEnabled(true);
            break;
        default:
            break;
         }
    }
    update();
}


void Lighting::renameTable(int row, int column)
{
    QTableWidgetItem *item = m_pLuminariesTable->item(row, column);
    const int nameCoulumn = 1;
    String newName;
    String oldName;

    if (m_bUpdateLuminariesTable || m_pCurrentLight == nullptr || nameCoulumn != 1) return;

    if (item == nullptr) 
    {
        m_pCurrentLight->SetObjectName(newName);
        return;
    }

    oldName = m_pCurrentLight->GetObjectName();
    newName = item->text().toUtf8().constData();

    if (oldName == newName) return;

    m_pCurrentLight->SetObjectName(newName);
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::typeLightChanged(int index)
{
    m_pCurrentLight->SetType(static_cast<Light::LightTypes>(index));
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::createNewLight()
{
    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetObjectName("ExtraLight");
    pLight->SetPosition(0.0, 450.0, 70.0);
    fillLuminariesTable();
    m_pLuminariesTable->selectRow(m_pLuminariesTable->rowCount() - 1);
    emit setEnabledCreate(canCreateLight());
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::destroyLight()
{
    if (m_pCurrentLight == nullptr)
        return;
    graphicsScene()->DestroyExtraLight(m_pCurrentLight);
    fillLuminariesTable();
    if (m_pLuminariesTable->rowCount() > 0)
        m_pLuminariesTable->selectRow(m_pLuminariesTable->rowCount() - 1);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::ambientChanged()
{
    Color clr = m_pCurrentLight->GetAmbientColor();
    QColor newCol = QColorDialog::getColor(QColor(clr.GetRed(), clr.GetGreen(), clr.GetBlue()), this);
    if (newCol.isValid())
    {
        m_pCurrentLight->SetAmbientColor(Color(newCol.red(), newCol.green(), newCol.blue()));
        if (!m_pAmbientLabel) return;
        QImage imageBackground = QImage(24, 24, QImage::Format_ARGB32_Premultiplied);
        QPainter paint(&imageBackground);
        paint.fillRect(0, 0, 24, 24, newCol);
        m_pAmbientLabel->setPixmap(QPixmap::fromImage(imageBackground));
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::diffuseChanged()
{
    Color clr = m_pCurrentLight->GetDiffuseColor();
    QColor newCol = QColorDialog::getColor(QColor(clr.GetRed(), clr.GetGreen(), clr.GetBlue()),this);
    if (newCol.isValid())
    {
        m_pCurrentLight->SetDiffuseColor(Color(newCol.red(), newCol.green(), newCol.blue()));
        if (!m_pDiffuseLabel) return;
        QImage imageBackground = QImage(24, 24, QImage::Format_ARGB32_Premultiplied);
        QPainter paint(&imageBackground);
        paint.fillRect(0, 0, 24, 24, newCol);
        m_pDiffuseLabel->setPixmap(QPixmap::fromImage(imageBackground));
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::specularChanged()
{
    Color clr = m_pCurrentLight->GetSpecularColor();
    QColor newCol = QColorDialog::getColor(QColor(clr.GetRed(), clr.GetGreen(), clr.GetBlue()), this);
    if (newCol.isValid())
    {
        m_pCurrentLight->SetSpecularColor(Color(newCol.red(), newCol.green(), newCol.blue()));
        if (!m_pSpecularLabel) return;
        QImage imageBackground = QImage(24, 24, QImage::Format_ARGB32_Premultiplied);
        QPainter paint(&imageBackground);
        paint.fillRect(0, 0, 24, 24, newCol);
        m_pSpecularLabel->setPixmap(QPixmap::fromImage(imageBackground));
    }
}

//-------------------------------------------------------------------------
//
// ---
void Lighting::staticposition(bool bValue)
{
    m_pCurrentLight->SetStaticLight(bValue);
    m_contrLight->InitWidget();
    emit setCheckStatic(m_pCurrentLight->IsStaticLight());
    update();
}

//-------------------------------------------------------------------------
//
// ---
void Lighting::exponentChanged(int nValue)
{

    m_pCurrentLight->SetSpotExponent(static_cast<float>(nValue));
    update();
}

//-------------------------------------------------------------------------
// 1/(constant + linear*d + quadratic*d*d)
// ---
void Lighting::constantChanged(int nValue)
{
    m_pCurrentLight->SetConstantAttenuation(static_cast<float>(nValue)/100);
    update();
}

//-----------------------------------------------------------------------------
// 1/(constant + linear*d + quadratic*d*d)
// ---
void Lighting::linearChanged(int nValue)
{
    m_pCurrentLight->SetLinearAttenuation(static_cast<float>(nValue) / 100000.0f);
    update();
}

//-----------------------------------------------------------------------------
// 1/(constant + linear*d + quadratic*d*d)
// ---
void Lighting::quadraticChanged(int nValue)
{
    m_pCurrentLight->SetQuadraticAttenuation(static_cast<float>(nValue)/100000000.0f);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::angleValueChanged(double fValue)
{
    m_pCurrentLight->SetSpotCutoffAngle(static_cast<float>(fValue));
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::dirXValueChanged(double fValue)
{
    Vector3DF dir = m_pCurrentLight->GetSpotDirection();
    dir.x = fValue;
    m_pCurrentLight->SetSpotDirection(dir);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::dirYValueChanged(double fValue)
{
    Vector3DF dir = m_pCurrentLight->GetSpotDirection();
    dir.y = fValue;
    m_pCurrentLight->SetSpotDirection(dir);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::dirZValueChanged(double fValue)
{
    Vector3DF dir = m_pCurrentLight->GetSpotDirection();
    dir.z = fValue;
    m_pCurrentLight->SetSpotDirection(dir);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::enabledLight(bool checked)
{
    QCheckBox* checkBox = qobject_cast<QCheckBox*>(sender());
    Light* pLight = m_lightAndCheckBox[checkBox];

    if (checkBox == nullptr || m_pCurrentLight == nullptr || pLight == nullptr)
        return;

    pLight->SetLightEnabled(checked);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(Point3DF(0.0f, 40.0f, 1000.0f));
    viewport()->GetCamera()->SetUpVector(Vector3DF(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetPositionTarget(Point3DF(0.0f, 100.0f, -1.0f));
    viewport()->GetCamera()->RotateAboutTarget(Vector3DF::xAxis, -0.5);

    mainLight()->SetType(Light::DirectionLight);
    mainLight()->SetPosition(0.0, 350.0, 70.0);
    mainLight()->SetDoubleSided(false);
    mainLight()->SetStaticLight(true);

    Light* pLight = graphicsScene()->CreateExtraLight();
    pLight->SetObjectName("PointLight");
    pLight->SetType(Light::PointLight);
    pLight->SetPosition(-380.0, 80.0, 100.0);
    pLight->SetDiffuseColor(Color(51, 51, 51, 255));
    pLight->SetDoubleSided(false);
    pLight->SetStaticLight(true);

    pLight = graphicsScene()->CreateExtraLight();
    pLight->SetObjectName("DirectionLight");
    pLight->SetType(Light::DirectionLight);
    pLight->SetPosition(380.0, 80.0, 100.0);
    pLight->SetDiffuseColor(Color(89, 89, 89, 255));
    pLight->SetDoubleSided(false);
    pLight->SetStaticLight(true);

    m_contrLight = new ProcessLight(mainLight(), graphicsScene());
    Object::Connect(m_contrLight, &ProcessLight::valueXMainLightChanged, this, &Lighting::valueXMainLightChanged);
    Object::Connect(m_contrLight, &ProcessLight::valueYMainLightChanged, this, &Lighting::valueYMainLightChanged);
    Object::Connect(m_contrLight, &ProcessLight::valueZMainLightChanged, this, &Lighting::valueZMainLightChanged);

    Object::Connect(m_contrLight, &ProcessLight::valueAMainLightChanged, this, &Lighting::valueAMainLightChanged);
    Object::Connect(m_contrLight, &ProcessLight::valueBMainLightChanged, this, &Lighting::valueBMainLightChanged);

    createScene();
    fillLuminariesTable();
    m_pLuminariesTable->selectRow(m_pLuminariesTable->rowCount() - 1);
}

//-----------------------------------------------------------------------------
// 
// ---
void Lighting::fillLuminariesTable()
{
    m_bUpdateLuminariesTable = true;
    m_pLuminariesTable->clear();
    m_lightAndCheckBox.clear();
    int count = 1; // main mainLight is always
    std::list<Light*> lstLight = graphicsScene()->GetExtraLights();
    m_pLuminariesTable->setRowCount(count + static_cast<int>(lstLight.size()));
    int indexRow = 0;
    m_pLuminariesTable->setCellWidget(indexRow, 0, createCheckBoxWidget(mainLight()));
    m_pLuminariesTable->setItem(indexRow, 1, new QTableWidgetItem(mainLight()->GetObjectName().c_str()));

#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
    m_pLuminariesTable->item(indexRow, 1)->setData(RoleLight, QVariant(qVariantFromValue(mainLight())));
#else
    m_luminariesTable->item(indexRow, 1)->setData(RoleLight, QVariant(QVariant::fromValue(mainLight())));
#endif

    m_pLuminariesTable->setItem(indexRow, 2, new QTableWidgetItem(String(mainLight()->GetLightID()).c_str()));
    indexRow++;

    for (auto it = lstLight.begin(); it != lstLight.end(); ++it)
    {
        Light* pLight = *(it);
        QWidget* checkBoxWidget = createCheckBoxWidget(pLight);
        m_pLuminariesTable->setCellWidget(indexRow, 0, checkBoxWidget);
        m_pLuminariesTable->setItem(indexRow, 1, new QTableWidgetItem(pLight->GetObjectName().c_str()));
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
        m_pLuminariesTable->item(indexRow, 1)->setData(RoleLight, QVariant(qVariantFromValue(pLight)));
#else
        m_luminariesTable->item(indexRow, 1)->setData(RoleLight, QVariant(QVariant::fromValue(pLight)));
#endif
        m_pLuminariesTable->setItem(indexRow, 2, new QTableWidgetItem(String(pLight->GetLightID()).c_str()));
        indexRow++;
    }

    for (int i = 0; i < m_pLuminariesTable->rowCount(); i++)
    {
        QTableWidgetItem* selectedItem;
        int nameColumn = 1;
        int idCoulumn = 2;
        if (i == 0)
        {
            selectedItem = m_pLuminariesTable->item(i, nameColumn);
            selectedItem->setFlags(selectedItem->flags()^Qt::ItemIsEditable);
        }
        selectedItem = m_pLuminariesTable->item(i, idCoulumn);
        selectedItem->setFlags(selectedItem->flags()^Qt::ItemIsEditable);
    }

    m_bUpdateLuminariesTable = false;
}
