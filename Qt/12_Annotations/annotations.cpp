#include "annotations.h"
#include <scenegenerator.h>
#include <vsn_lineardimensionrep.h>
#include <vsn_angledimensionrep.h>
#include <vsn_diameterdimensionrep.h>
#include <QEvent>
#include <QFile>
#include <QActionGroup>
#include <mesh.h>
#include <surface.h>
#include <action_point.h>
#include "inputpprocess.h"
#include <last.h>


/* Properties */
Properties::Properties(const QString& strTitle, GeometryRep* dimensionRep, QWidget* parent)
    : QGroupBox(parent)
    , m_dimensionRep(nullptr)
    , m_commentRep(nullptr)
{
    setTitle(strTitle);
    QString str;
    QFormLayout* vGroupLayout = new QFormLayout(this);
    if (m_dimensionRep = dynamic_cast<DimensionRep*>(dimensionRep))
    {
        m_cbTextOrientation = new QComboBox(this);
        m_cbTextOrientation->addItem("Freeze", QVariant(DimensionGeometry::to_Freeze));
        m_cbTextOrientation->addItem("ScreenOnly", QVariant(DimensionGeometry::to_ScreenOnly));
        m_cbTextOrientation->addItem("Readable", QVariant(DimensionGeometry::to_Readable));
        m_cbTextOrientation->setCurrentIndex(static_cast<int>(m_dimensionRep->GetTextOrientation()));
        connect(m_cbTextOrientation, SIGNAL(currentIndexChanged(int)), this, SLOT(textOrientationChanged(int)));

        m_cbTextVPosition = new QComboBox(this);
        m_cbTextVPosition->addItem("Above", QVariant(DimensionGeometry::vpos_Above));
        m_cbTextVPosition->addItem("Below", QVariant(DimensionGeometry::vpos_Below));
        m_cbTextVPosition->addItem("Center", QVariant(DimensionGeometry::vpos_Center));
        m_cbTextVPosition->setCurrentIndex(static_cast<int>(m_dimensionRep->GetTextVPosition()));
        connect(m_cbTextVPosition, SIGNAL(currentIndexChanged(int)), this, SLOT(vTextOrientationChanged(int)));

        m_cbTextHPosition = new QComboBox(this);
        m_cbTextHPosition->addItem("Left", QVariant(DimensionGeometry::hpos_Left));
        m_cbTextHPosition->addItem("Right", QVariant(DimensionGeometry::hpos_Right));
        m_cbTextHPosition->addItem("Center", QVariant(DimensionGeometry::hpos_Center));
        m_cbTextHPosition->addItem("Auto", QVariant(DimensionGeometry::hpos_Auto));
        m_cbTextHPosition->setCurrentIndex(static_cast<int>(m_dimensionRep->GetTextHPosition()));
        connect(m_cbTextHPosition, SIGNAL(currentIndexChanged(int)), this, SLOT(hTextOrientationChanged(int)));

        vGroupLayout->addRow("Text orientation", m_cbTextOrientation);
        vGroupLayout->addRow("Text vert position", m_cbTextVPosition);
        vGroupLayout->addRow("Text horz position", m_cbTextHPosition);

        if (dynamic_cast<LinearDimensionRep*>(dimensionRep)) str = "Constructs the linear dimension of a vertix edge";
        else if (dynamic_cast<AngleDimensionRep*>(dimensionRep)) str = "Constructs the  angle dimension between two straight edges";
        else if (dynamic_cast<DiameterDimensionRep*>(dimensionRep)) str = "Constructs the diameter dimension of arc edge";
        else if (dynamic_cast<RadialDimensionRep*>(dimensionRep)) str = "Constructs the diameter dimension of arc edge";
    }
    else if (m_commentRep = dynamic_cast<CommentRep*>(dimensionRep))
    {
        m_edit = new QLineEdit("Text");
        connect(m_edit, SIGNAL(textChanged(const QString&)), this, SLOT(textCommentChanged(const QString&)));

        m_cbTextborder = new QComboBox(this);
        m_cbTextborder->addItem("NoneBorder", QVariant(0));
        m_cbTextborder->addItem("BottomBorder", QVariant(1));
        m_cbTextborder->addItem("Border", QVariant(2));
        m_cbTextborder->setCurrentIndex(static_cast<int>(2));
        connect(m_cbTextborder, SIGNAL(currentIndexChanged(int)), this, SLOT(textBorderChanged(int)));

        m_chekAuto = new QCheckBox(this);
        m_chekAuto->setChecked(true);
        m_commentRep->SetTextAutoAlignment(true);
        connect(m_chekAuto, SIGNAL(stateChanged(int)), this, SLOT(enableChanged(int)));

        m_chekScalable = new QCheckBox(this);
        m_chekScalable->setChecked(m_commentRep->IsScalable());
        connect(m_chekScalable, SIGNAL(stateChanged(int)), this, SLOT(enableScale(int)));

        vGroupLayout->addRow("Text", m_edit);
        vGroupLayout->addRow("Text border", m_cbTextborder);
        vGroupLayout->addRow("Auto Alignmen", m_chekAuto);
        vGroupLayout->addRow("Scalable", m_chekScalable);
        str = "Constructs the comments of a face vertix edge";
    }

    m_btnCancel = new QToolButton();
    m_btnCancel->setText("Cancel");
    QObject::connect(m_btnCancel, SIGNAL(released()), this, SIGNAL(destroyProp()));
    m_pInfo = new QLabel(str);

    vGroupLayout->addRow("Cancel", m_btnCancel);
    vGroupLayout->addRow(m_pInfo);
}

// ---
Properties::~Properties()
{
}

// ---
void Properties::textBorderChanged(int index)
{
    QVariant var = m_cbTextborder->itemData(index);
    m_commentRep->SetFrameBorder((CommentRep::FrameBorder)var.toUInt());
    emit updateView();
}

// ---
void Properties::textOrientationChanged(int index)
{
    QVariant var = m_cbTextOrientation->itemData(index);
    m_dimensionRep->SetTextOrientation((DimensionGeometry::TextOrientation)var.toUInt());
    emit updateView();
}

// ---
void Properties::vTextOrientationChanged(int index)
{
    QVariant var = m_cbTextVPosition->itemData(index);
    m_dimensionRep->SetTextVPosition((DimensionGeometry::TextVPosition)var.toUInt());
    emit updateView();
}

// ---
void Properties::hTextOrientationChanged(int index)
{
    QVariant var = m_cbTextHPosition->itemData(index);
    m_dimensionRep->SetTextHPosition((DimensionGeometry::TextHPosition)var.toUInt());
    emit updateView();
}

// ---
void Properties::textCommentChanged(const QString& str)
{
    m_commentRep->SetText(str.toStdWString());
    emit updateView();
}
// ---
void Properties::enableChanged(int index)
{
    m_commentRep->SetTextAutoAlignment(index);
}

// ---
void Properties::enableScale(int index)
{
    m_commentRep->SetScalable(index);
}


/* Annotations */
Annotations::Annotations()
    : m_state(Annotations::Select)
    , m_mainLayout(nullptr)
    , m_properties(nullptr)
    , m_pModel(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_pGroupFilter(nullptr)
    , m_pPrCurent(nullptr)
{
    loadFile();
}

// ---
Annotations::~Annotations()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator)
    VSN_DELETE_AND_NULL(m_pPrCurent)
}

// ---
bool Annotations::isValid() const
{
    return m_pModel != nullptr;
}

// ---
void Annotations::setMainLayout(QVBoxLayout* mainLayout)
{
    m_mainLayout = mainLayout;
}

// ---
void Annotations::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 500.0));
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    m_ptrSelectManager = std::make_shared<SelectionManager>();
    m_ptrSelectManager->SetSceneContent(sceneContent());
    m_ptrSelectManager->SetObjectPickSelection(objectPickSelection());
    m_ptrSelectManager->SetSelectionMode(SelectionManager::SelectionMode::SingleSelection);
    m_ptrSelectManager->SetDynamicHighlighting(true);
    m_ptrSelectManager->SetBodySelectionEnabled(true);
    m_ptrSelectManager->SetFaceSelectionEnabled(false);
    m_ptrSelectManager->SetEdgeSelectionEnabled(false);
    m_ptrSelectManager->SetVertexSelectionEnabled(false);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalStateModified, this, &QtOpenGLWidget::updateWidget);
    m_state = Annotations::Select;
    updateButtons();
    updateActionCheckFilter();
}

// ---
void Annotations::loadFile()
{
    QFile file(":/res/model.c3d");
    if (!file.open(QFile::ReadOnly))
        return;
    QByteArray byteData = file.readAll();
    m_pModel = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length());
    if (m_pModel != nullptr)
    {
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        QtVision::createProcessesCameraControls(graphicsEngine());
        ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &Annotations::slotFinishBuildRep);
        m_pSceneGenerator->CreateSceneSegment(m_pModel, pTopSegment);
        m_pSceneGenerator->StartBuildGeometry();
    }
}

// ---
void Annotations::updateButtons()
{
    emit setCheckedSelect(m_state == Annotations::Select);
    emit setCheckedLinear(m_state == Annotations::LinearDimension);
    emit setCheckedAngle(m_state == Annotations::AngleDimension);
    emit setCheckedDiameter(m_state == Annotations::DiameterDimension);
    emit setCheckedRadial(m_state == Annotations::RadialDimension);
    emit setCheckedComment(m_state == Annotations::Comment);
}

// ---
void Annotations::SelectModeChanged(int index)
{
    if(m_ptrSelectManager)
        m_ptrSelectManager->SetSelectionMode((SelectionManager::SelectionMode)(index + 1));
}
// ---
void Annotations::removePropertiesWidget()
{
    if (m_properties)
    {
        m_mainLayout->removeWidget(m_properties);
        delete m_properties;
        m_properties = nullptr;
    }
}
// ---
void Annotations::clearProperties()
{
    removePropertiesWidget();
    m_state = Annotations::Select;
    updateButtons();
}
// ---
MbCartPoint3D Annotations::mapPointOnPlane(int x, int y, const MbPlane& pl) const
{
    MbCartPoint3D retPnt; 
    Point3DF worldPoint;
    MbCartPoint logPos(x, y);
    viewport()->ConvertScreenPointToParallelScreenPlane(logPos, MbCartPoint3D(), worldPoint);
    double u, v;
    if (pl.NearDirectPointProjection(worldPoint, viewport()->GetCamera()->GetForward(), u, v, true))
        pl.PointOn(u, v, retPnt);
    return retPnt;
}
// ---
void Annotations::slotFinishBuildRep()
{
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}
// ---
void Annotations::stopBuildDimensions()
{
    VSN_DELETE_AND_NULL(m_pPrCurent);
    Object::Connect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    m_ptrSelectManager->SetSelectionMode(SelectionManager::SelectionMode::SingleSelection);
    m_ptrSelectManager->SetBodySelectionEnabled(true);
    m_ptrSelectManager->SetFaceSelectionEnabled(false);
    m_ptrSelectManager->SetEdgeSelectionEnabled(false);
    m_ptrSelectManager->SetVertexSelectionEnabled(false);
    clearProperties();
    updateActionCheckFilter();
}
// ---
void Annotations::createLinearDimensions()
{
    clearProperties();
    VSN_DELETE_AND_NULL(m_pPrCurent);
    Object::Disconnect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    InputLinearDimension* pProcess = new InputLinearDimension(m_pModel, m_ptrSelectManager.get(), graphicsView(), nullptr);
    m_pPrCurent = pProcess;
    m_properties = new Properties(QStringLiteral("Linear properties"), pProcess->m_pLinearDimensionRep);
    QObject::connect(m_properties, SIGNAL(updateView()), this, SLOT(update()));
    QObject::connect(m_properties, SIGNAL(destroyProp()), this, SLOT(stopBuildDimensions()));
    m_mainLayout->addWidget(m_properties);
    m_state = Annotations::LinearDimension;
    updateActionCheckFilter();
    updateButtons();
    emit setSelectMode(0);
}
// ---
void Annotations::createAngleDimensions()
{
    clearProperties();
    VSN_DELETE_AND_NULL(m_pPrCurent);
    Object::Disconnect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    InputAngleDimensions* pProcess = new InputAngleDimensions(m_pModel, m_ptrSelectManager.get(), graphicsView(), nullptr);
    m_pPrCurent = pProcess;
    m_properties = new Properties(QStringLiteral("Linear properties"), pProcess->m_pAngelDimensionRep);
    QObject::connect(m_properties, SIGNAL(updateView()), this, SLOT(update()));
    QObject::connect(m_properties, SIGNAL(destroyProp()), this, SLOT(stopBuildDimensions()));
    m_mainLayout->addWidget(m_properties);
    m_state = Annotations::AngleDimension;
    updateActionCheckFilter();
    updateButtons();
    emit setSelectMode(1);
}
//---
void Annotations::createDiameterDimensions()
{
    clearProperties();
    VSN_DELETE_AND_NULL(m_pPrCurent);
    Object::Disconnect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    InputDiameterDimension* pProcess = new InputDiameterDimension(m_pModel, m_ptrSelectManager.get(), graphicsView(), nullptr);
    m_pPrCurent = pProcess;
    m_properties = new Properties(QStringLiteral("Linear properties"), pProcess->m_pDiameterDimensionRep);
    QObject::connect(m_properties, SIGNAL(updateView()), this, SLOT(update()));
    QObject::connect(m_properties, SIGNAL(destroyProp()), this, SLOT(stopBuildDimensions()));
    m_mainLayout->addWidget(m_properties);
    m_state = Annotations::DiameterDimension;
    updateActionCheckFilter();
    updateButtons();
    emit setSelectMode(0);
}
//---
void Annotations::createRadialDimensions()
{
    clearProperties();
    VSN_DELETE_AND_NULL(m_pPrCurent);
    Object::Disconnect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    InputRadialDimension* pProcess = new InputRadialDimension(m_pModel, m_ptrSelectManager.get(), graphicsView(), nullptr);
    m_pPrCurent = pProcess;
    m_properties = new Properties(QStringLiteral("Linear properties"), pProcess->m_pRadialDimensionRep);
    QObject::connect(m_properties, SIGNAL(updateView()), this, SLOT(update()));
    QObject::connect(m_properties, SIGNAL(destroyProp()), this, SLOT(stopBuildDimensions()));
    m_mainLayout->addWidget(m_properties);
    m_state = Annotations::RadialDimension;
    updateActionCheckFilter();
    updateButtons();
    emit setSelectMode(0);
}
//---
void Annotations::createComment()
{
    clearProperties();
    VSN_DELETE_AND_NULL(m_pPrCurent);
    Object::Disconnect(m_ptrSelectManager.get(), &SelectionManager::signalItemSelectModified, this, &Annotations::slotItemSelectModified);
    InputComment* pProcess = new InputComment(m_pModel, m_ptrSelectManager.get(), graphicsView(), nullptr);
    m_pPrCurent = pProcess;
    m_properties = new Properties(QStringLiteral("Linear properties"), pProcess->m_pCommentRep);
    QObject::connect(m_properties, SIGNAL(updateView()), this, SLOT(update()));
    QObject::connect(m_properties, SIGNAL(destroyProp()), this, SLOT(stopBuildDimensions()));
    m_mainLayout->addWidget(m_properties);
    m_state = Annotations::Comment;
    updateActionCheckFilter();
    updateButtons();
    emit setSelectMode(0);
}
// ---
void Annotations::mousePressEvent(QMouseEvent* event)
{
    QtOpenGLSceneWidget::mousePressEvent(event);
    if (event->button() != Qt::LeftButton)
        return;
    if (m_pPrCurent) 
        ((InputLinearDimension*)(m_pPrCurent))->mousePressEvent(event);
}
// ---
void Annotations::mouseMoveEvent(QMouseEvent* event)
{
    if (m_pPrCurent)
    {
        if (m_pPrCurent->m_mode == InputProcessBase::ModeMeasure::mm_End)
            stopBuildDimensions();
        else m_pPrCurent->mouseMoveEvent(event);
    }
    else 
        QtOpenGLSceneWidget::mouseMoveEvent(event);
}
// ---
void Annotations::updateActionCheckFilter()
{
    Filter filer = m_ptrSelectManager->GetFilterObject();
    auto lstActions = m_pGroupFilter->actions();
    for (auto it = lstActions.begin(); it != lstActions.end(); ++it)
    {
        QAction* action = (*it);
        if (action->objectName() == QString("ID_:/res/filterbody24x24.png"))
        {
            if (m_state == State::Select)
            {
                action->setEnabled(true);
                action->setChecked(filer.CheckFlag(SubBody));
            }
            else
            {
                action->setEnabled(false);
                filer.SetFlag(SubBody,false);
            }
            action->setChecked(filer.CheckFlag(SubBody));
        }
        else if (action->objectName() == QString("ID_:/res/filterface24x24.png"))
        {
            if (m_state == State::Comment)
            {
                action->setEnabled(true);
                action->setChecked(filer.CheckFlag(SubFace));
            }
            else
            {
                action->setEnabled(false);
                filer.SetFlag(SubFace,false);
            }
            action->setChecked(filer.CheckFlag(SubFace));
        }
        else if (action->objectName() == QString("ID_:/res/filteredge24x24.png"))
        {
            if (m_state == State::Select )
            {
                action->setEnabled(false);
                filer.SetFlag(SubEdge,false);
            }
            else
            {
                action->setEnabled(true);
                action->setChecked(filer.CheckFlag(SubEdge));
            }
        }
        else if (action->objectName() == QString("ID_:/res/filtervertex24x24.png"))
        {
            if (m_state == State::Comment|| m_state == State::LinearDimension)
            {
                action->setEnabled(true);
                action->setChecked(filer.CheckFlag(SubVertex));
            }
            else
            {
                action->setEnabled(false);
                filer.SetFlag(SubVertex,false);
            }
        }
    }
}
// ---
void Annotations::slotFilterTriggered(QAction* action)
{
    Filter filer = m_ptrSelectManager->GetFilterObject();
    if (action->objectName() == QString("ID_:/res/filterbody24x24.png"))
        m_ptrSelectManager->SetBodySelectionEnabled(action->isChecked());
    else if (action->objectName() == QString("ID_:/res/filterface24x24.png"))
        m_ptrSelectManager->SetFaceSelectionEnabled(action->isChecked());
    else if (action->objectName() == QString("ID_:/res/filteredge24x24.png"))
        m_ptrSelectManager->SetEdgeSelectionEnabled(action->isChecked());
    else if (action->objectName() == QString("ID_:/res/filtervertex24x24.png"))
        m_ptrSelectManager->SetVertexSelectionEnabled(action->isChecked());
    updateActionCheckFilter();
}
// ---
void Annotations::slotItemSelectModified()
{
    auto lstItem = m_ptrSelectManager->GetSelectionItems();
    emit setDeleteEnabled(false);
    if (lstItem.size() == 0) return;
    for (auto it = lstItem.begin(); it != lstItem.end(); ++it)
    {
        InstSelectionItem* item = dynamic_cast<InstSelectionItem*>(*it);
        GeometryRep * pRep = item->GetSceneSegment()->GetRepresentation();
        if (DimensionRep* pDimension = dynamic_cast<DimensionRep*>(pRep))
        {
            m_IdCurentSegment = item->GetNodeKey();
            emit setDeleteEnabled(true);
            break;
        }
        else if (CommentRep* pComment = dynamic_cast<CommentRep*>(pRep))
        {
            m_IdCurentSegment = item->GetNodeKey();
            emit setDeleteEnabled(true);
            break;
        }
    }
}
void Annotations::deleteObject()
{
    SceneSegment* pSegment =  sceneContent()->GetSegment(m_IdCurentSegment);
    if (!pSegment) return;
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    pTopSegment->RemoveSegment(pSegment);
    VSN_DELETE_AND_NULL(pSegment)
}
