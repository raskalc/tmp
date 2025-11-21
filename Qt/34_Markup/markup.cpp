#include "markup.h"
#include<qfile.h>
#include <QHeaderView>
#include <QFileDialog>

#include <vsn_markup.h>
#include <vsn_painter.h>

#include <last.h>

using namespace VSN;

//-----------------------------------------------------------------------------
// 
// ---
MarkerupWidget::MarkerupWidget(QWidget* pParent) : QtVision::QtOpenGLSceneWidget(pParent)
    , m_model(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_pPrMainMarkUp(nullptr)
    , m_nSize(5)
    , m_clrMarker(255, 0, 0)
{
    QtVision::createProcessesCameraControls(graphicsEngine());
    setMinimumSize(100, 100);

    QFile file(":/res/model.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray byteData = file.readAll();
    m_model = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length());
    m_pPrMainMarkUp = new PrMainMarkup(graphicsScene());
}

//-----------------------------------------------------------------------------
// 
// ---
MarkerupWidget::~MarkerupWidget()
{
    m_pTabel->clear();
    VSN_ASSERT(m_pSceneGenerator == nullptr);
    VSN_DELETE_AND_NULL(m_pPrMainMarkUp)
}
//-----------------------------------------------------------------------------
// 
// ---
void MarkerupWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(Color(255,255,255), Color(255,255,255));
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 300.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    graphicsView()->GetOrientationMarker()->SetVisible(false);


    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
    Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &MarkerupWidget::slotFinishBuildRep);
    Object::Connect(viewport(), &Viewport::RefreshScreen, this, &QtOpenGLWidget::repaintWidget);
    Object::Connect(camera(), &Camera::OnCameraModified, this, &MarkerupWidget::slotCameraModified);
    m_pSceneGenerator->CreateSceneSegment(m_model, pTopSegment);
    m_pSceneGenerator->StartBuildGeometry();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::slotCameraModified()
{
    Reset();
    if (m_nCurentIndex == -1) return;
    MarkupItem* pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
    pItem->SetVisible(false);
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::LineMarkUp(bool bValue)
{
    if (bValue)
    {
        MarkupItem* pItem = nullptr;
        if (m_nCurentIndex != -1) pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
        if (pItem) pItem->SetVisible(false);
        emit setRectChecked(false);
        emit setCirclChecked(false);
        emit setEllipsChecked(false);
        emit setPathChecked(false);
        m_pPrMainMarkUp->CreatePrMarkupGeom(PrMainMarkup::TypeEditerMarkup::mrk_LineSegment);
        emit setEnabledCreat(true);
    }
    //else
       // m_pPrMainMarkUp->StopPrMarkupGeom();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::RectMarkUp(bool bValue)
{
    if (bValue)
    {
        MarkupItem* pItem = nullptr;
        if (m_nCurentIndex != -1) pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
        if (pItem) pItem->SetVisible(false);
        emit setLineChecked(false);
        emit setPathChecked(false);
        emit setCirclChecked(false);
        emit setEllipsChecked(false);
        m_pPrMainMarkUp->CreatePrMarkupGeom(PrMainMarkup::TypeEditerMarkup::mrk_Rect);
        emit setEnabledCreat(true);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::CircleMarkUp(bool bValue)
{
    if (bValue)
    {
        MarkupItem* pItem = nullptr;
        if (m_nCurentIndex != -1) pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
        if (pItem) pItem->SetVisible(false);
        emit setLineChecked(false);
        emit setPathChecked(false);
        emit setRectChecked(false);
        emit setEllipsChecked(false);
        m_pPrMainMarkUp->CreatePrMarkupGeom(PrMainMarkup::TypeEditerMarkup::mrk_Circle);
        emit setEnabledCreat(true);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::EllipsMarkUp(bool bValue)
{
    if (bValue)
    {
        MarkupItem* pItem = nullptr;
        if (m_nCurentIndex != -1) pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
        if (pItem) pItem->SetVisible(false);
        emit setLineChecked(false);
        emit setPathChecked(false);
        emit setRectChecked(false);
        emit setCirclChecked(false);
        m_pPrMainMarkUp->CreatePrMarkupGeom(PrMainMarkup::TypeEditerMarkup::mrk_Ellipse);
        emit setEnabledCreat(true);
    }
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::PathMarkUp(bool bValue)
{
    if (bValue)
    {
        MarkupItem* pItem = nullptr;
        if (m_nCurentIndex != -1) pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
        if (pItem) pItem->SetVisible(false);
        emit setLineChecked(false);
        emit setRectChecked(false);
        emit setCirclChecked(false);
        m_pPrMainMarkUp->CreatePrMarkupGeom(PrMainMarkup::TypeEditerMarkup::mrk_Path);
        emit setEnabledCreat(true);
    }
    //else
        //m_pPrMainMarkUp->StopPrMarkupGeom();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::CreateMarkUp()
{
    Camera* pCamera = camera();
    m_nCurentIndex = m_pPrMainMarkUp->CreateMarkup(pCamera->GetPosition(),pCamera->GetTargetPosition(),pCamera->GetUpVector());
    fillTabel();
    m_pTabel->selectRow(m_nCurentIndex);
    emit setEnabledCreat(false);
    emit setLineChecked(false);
    emit setRectChecked(false);
    emit setCirclChecked(false);
    emit setEllipsChecked(false);
    emit setPathChecked(false);
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::Reset()
{
    m_pPrMainMarkUp->ResetGeoms();
    //m_pPrMainMarkUp->StopPrMarkupGeom();
    emit setEnabledCreat(false);
    emit setLineChecked(false);
    emit setRectChecked(false);
    emit setCirclChecked(false);
    emit setEllipsChecked(false);
    emit setPathChecked(false);
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::Delete()
{
    if (m_nCurentIndex == -1) return;
    m_pPrMainMarkUp->DeleteMarkup(m_nCurentIndex);
    m_nCurentIndex = -1;
    fillTabel();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::ChangeColor(const QColor& color)
{
    m_clrMarker = Color(color.red(), color.green(), color.blue());
    m_pPrMainMarkUp->SetPen(Pen(m_clrMarker, m_nSize));
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::ChangedSize(int nValue)
{
    m_nSize = nValue;
    m_pPrMainMarkUp->SetPen(Pen(m_clrMarker, m_nSize));
}

//-----------------------------------------------------------------------------
//
// ---
void  MarkerupWidget::ExportSVG()
{
    MarkupItem* pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
    if (!pItem) return;

    const QString lastUserPath;
    QString oneLineFilters = "SVG (*.svg)";
#ifdef Q_OS_WIN
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save file"), lastUserPath, oneLineFilters);
#else 
    const QString fileName = QFileDialog::getSaveFileName(this, tr("Save file"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif 
    std::string strout;
    pItem->WriteInto(strout);
    if (!fileName.isEmpty())
    {
        QByteArray ba = fileName.toLocal8Bit();
        const char* c_str = ba.data();
        pItem->WriteToSVG(VSN::String(c_str));
    }
}

//-----------------------------------------------------------------------------
//
// ---
void  MarkerupWidget::WriteInto()
{
    MarkupItem* pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
    if (!pItem) return;
    std::string strout;
    pItem->WriteInto(strout);
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::ImportSVG()
{
    MarkupItem* pItem = nullptr;
    if(m_nCurentIndex!=-1) pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex); 
    if (pItem) pItem->SetVisible(false);

    m_nCurentIndex = m_pPrMainMarkUp->CreateMarkup(camera()->GetPosition(), camera()->GetTargetPosition(), camera()->GetUpVector());
    pItem = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
    if (!pItem) return;
    const QString lastUserPath;
    QString oneLineFilters = "SVG (*.svg)";
#ifdef Q_OS_WIN
    QString file = QFileDialog::getOpenFileName(this, tr("Select file"), lastUserPath, oneLineFilters);
#else 
    QString file = QFileDialog::getOpenFileName(this, tr("Select file"), lastUserPath, oneLineFilters, nullptr, QFileDialog::DontUseNativeDialog);
#endif

    if (file.isEmpty()) return;

    QByteArray ba = file.toLocal8Bit();
    const char* c_str = ba.data();
    pItem->ReadFromSVG(String(c_str), graphicsScene());

    fillTabel();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::setTabel(QTableWidget* pTabel)
{
    m_pTabel = pTabel;
    m_pTabel->setColumnCount(2);
    m_pTabel->setShowGrid(false);
    m_pTabel->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_pTabel->setSelectionMode(QAbstractItemView::SingleSelection);
    m_pTabel->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_pTabel->setHorizontalHeaderItem(0, new QTableWidgetItem(QObject::tr("Name")));
    m_pTabel->setHorizontalHeaderItem(1, new QTableWidgetItem(QObject::tr("Time")));
    
    m_pTabel->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeMode::ResizeToContents);
    m_pTabel->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeMode::ResizeToContents);

    QObject::connect(pTabel, &QTableWidget::currentItemChanged, this, &MarkerupWidget::markupcurrentItemChanged);
}

//-----------------------------------------------------------------------------
// 
// ---
void MarkerupWidget::markupcurrentItemChanged(QTableWidgetItem* current, QTableWidgetItem* previous)
{
    MarkupItem* pMarkup = nullptr;
    int nOldIndex = m_pTabel->row(previous);
    if(nOldIndex != -1 )pMarkup = m_pPrMainMarkUp->GetMarkup(nOldIndex);
    if (pMarkup) pMarkup->SetVisible(false);
    m_nCurentIndex = m_pTabel->row(current);
    if(m_nCurentIndex!=-1) pMarkup = m_pPrMainMarkUp->GetMarkup(m_nCurentIndex);
    if (pMarkup)
    {
        Point3DF pos; Point3DF posTarget; Vector3DF upVector;
        pMarkup->GetParametrCamera(pos,posTarget,upVector);
        camera()->Init(pos, posTarget, upVector);
        pMarkup->SetVisible(true);
    }
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void MarkerupWidget::fillTabel()
{
    QObject::disconnect(m_pTabel, &QTableWidget::currentItemChanged, this, &MarkerupWidget::markupcurrentItemChanged);
    m_pTabel->clear();
    size_t nSize = m_pPrMainMarkUp->SizeMarkups();
    emit setEnabledSaveSVG(nSize != 0);
    emit setEnabledDelete(nSize != 0);
    m_pTabel->setRowCount(static_cast<int>(nSize));
    m_pTabel->setHorizontalHeaderItem(0, new QTableWidgetItem(QObject::tr("Name")));
    m_pTabel->setHorizontalHeaderItem(1, new QTableWidgetItem(QObject::tr("Time")));
    for (int i = 0; i < nSize; i++)
    {
        MarkupItem* item = m_pPrMainMarkUp->GetMarkup(i);
        m_pTabel->setItem(i, 0, new QTableWidgetItem(item->GetObjectName().c_str()));
        m_pTabel->setItem(i, 1, new QTableWidgetItem(item->GetDataTime().c_str()));
    }
    m_pTabel->selectRow(int(nSize - 1));
    QObject::connect(m_pTabel, &QTableWidget::currentItemChanged, this, &MarkerupWidget::markupcurrentItemChanged);
}
