#include "scenemodifier.h"
#include <cur_line_segment.h>
#include <cur_contour.h>
#include <action_solid.h>
#include <solid.h>
#include <reference_item.h>

#include <vsn_texture2d.h>
#include <last.h>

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
SceneModifier::SceneModifier(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_bIsCreated(false)
    , m_bResult(rt_Success)
    , m_angleValidValue(0.0)
    , m_angleExtrusion(0.0)
    , m_depthExtrusion(16.0)
    , m_pResSolid(nullptr)
    , m_pMathRep(nullptr)
    , m_pEditSegment(nullptr)
    , m_pNameMakers(nullptr)
    , m_pExtParams(nullptr)
    , m_pCurves(nullptr)
{
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
SceneModifier::~SceneModifier()
{
    clearGeometry();
}

//-----------------------------------------------------------------------------
// 
// ---
double SceneModifier::depthExtrusion() const
{
    return m_depthExtrusion;
}

//-----------------------------------------------------------------------------
// 
// ---
double SceneModifier::angleExtrusion() const
{
    return m_angleExtrusion;
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();

    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 40.0, 1000.0));
    viewport()->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetPositionTarget(MbCartPoint3D(0.0, 100.0, -1.0));
    viewport()->GetCamera()->RotateAboutTarget(MbVector3D::xAxis, -0.5);
    mainLight()->SetDoubleSided(false);

    m_pMathRep = new MathRepresentation();
    m_pMathRep->SetBuildType(CommandType::Synchronous);
    m_pEditSegment = new SceneSegment(m_pMathRep, sceneContent()->GetRootSegment());
    m_pEditSegment->SetRenderLayer(1);
    createScene();
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::createScene()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    SceneSegment* pSegment = new SceneSegment(GeometryFactory::Instance()->CreateRectangle(1024.0, 1024.0), pTopSegment);
    (*pSegment->GetMaterials().begin())->SetTexture(new Texture2D(ConvertToImage(QImage(":/res/dummy.png"))));

    MbMatrix3D relativeMatrix; relativeMatrix.Rotate(AXIS_0X, -M_PI_2);
    pSegment->GetTransform().SetMatrix(relativeMatrix);

    m_place.Init(relativeMatrix);
    createExtrusionSolid();

    RenderLayerSettings settings;
    settings.m_pMaterial.reset(new Material(Color(227, 66, 52)));
    settings.m_pMaterial->SetOpacity(0.75);
    graphicsView()->GetGraphicsScene()->SetRenderLayerSettings(1, settings);
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::createExtrusionSolid()
{
    ::ReleaseItem(m_pResSolid);
    if (m_pExtParams == nullptr)
        m_pExtParams = new ExtrusionValues(m_depthExtrusion, 0.0);
    if (m_pNameMakers != nullptr)
        m_pNameMakers->Flush();
    else
        m_pNameMakers = new PArray<MbSNameMaker>(0, 1, false);
    if (m_pCurves == nullptr)
    {
        MbCartPoint p1(0.0, 0.0), p2(300.0, 0.0), p3(300.0, 300.0), p4(-300.0, 300.0), p5(-300.0, -300.0), p6(0.0, -300.0);
        SPtr<MbLineSegment> Seg1(new MbLineSegment(p1, p2)), Seg2(new MbLineSegment(p2, p3)), Seg3(new MbLineSegment(p3, p4));
        SPtr<MbLineSegment> Seg4(new MbLineSegment(p4, p5)), Seg5(new MbLineSegment(p5, p6)), Seg6(new MbLineSegment(p6, p1));
        SPtr<MbContour> ptrContour(new MbContour());
        ptrContour->AddSegment(Seg1); ptrContour->AddSegment(Seg2); ptrContour->AddSegment(Seg3);
        ptrContour->AddSegment(Seg4); ptrContour->AddSegment(Seg5); ptrContour->AddSegment(Seg6);
        MbPlane* ptrSurface = new MbPlane(m_place);
        RPArray<MbContour> ptrContours;
        ptrContours.Add(ptrContour);
        m_pCurves = new MbSweptData(*ptrSurface, ptrContours);
    }

    MbVector3D extDir(0.0, 100.0, 0.0);
    m_pExtParams->side1.rake = m_angleExtrusion;
    m_pExtParams->side1.scalarValue = m_depthExtrusion;

    MbSNameMaker pNameMaker(10, MbSNameMaker::i_SideNone, 12);
    m_pNameMakers->Add(&pNameMaker);

    m_bResult = ::ExtrusionSolid(*m_pCurves, extDir, NULL, NULL, false, 
        *m_pExtParams, pNameMaker, *m_pNameMakers, m_pResSolid);
    if (m_bResult == rt_Success)
    {
        m_pMathRep->SetMathItem((MbItem*)m_pResSolid);
        ::AddRefItem(m_pResSolid);
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::clearGeometry()
{
    ::ReleaseItem(m_pResSolid);
    VSN_DELETE_AND_NULL(m_pCurves);
    VSN_DELETE_AND_NULL(m_pExtParams);
    VSN_DELETE_AND_NULL(m_pNameMakers);
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::depthChanged(double val)
{
    m_depthExtrusion = val;
    createExtrusionSolid();
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::angleChanged(double val)
{
    double saveAngle = m_angleExtrusion;
    m_angleExtrusion = val * M_DEGRAD;
    createExtrusionSolid();
    if (m_bResult == rt_Success)
    {
        m_angleValidValue = val;
        update();
    }
    else
    {
        emit setValue(m_angleValidValue);
        m_angleExtrusion = saveAngle;
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void SceneModifier::createOperation()
{
    if (m_bIsCreated)
        return;
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);
    m_pEditSegment->SetRenderLayer(0);
    m_bIsCreated = true;
    update();
}
