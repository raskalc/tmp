#include "boundingboxmodifier.h"
#include <vsn_geomsamples.h>
#include <qlogging.h>
#include <QFile>

#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
BoundingBoxModifier::BoundingBoxModifier(QWidget* /*pParent*/)
    : m_model(nullptr)
    , m_pSceneGenerator(new SceneGenerator())
    , m_pModelSegment(nullptr)
    , m_pBoundingBoxSegment(new SceneSegment(new BoundingBoxRep))
{
    QFile file(":/res/boundingboxmodifier.c3d");
    if (!file.open(QFile::ReadOnly))
        return;

    QByteArray byteData = file.readAll();
    if (m_model = m_pSceneGenerator->LoadModel(byteData.constData(), byteData.length()))
    {
        SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
        Q_ASSERT(pTopSegment != nullptr);
        m_pModelSegment = new SceneSegment(pTopSegment);
        ProgressBuild* pProgressBuild = m_pSceneGenerator->CreateProgressBuild();
        Object::Connect(pProgressBuild, &ProgressBuild::BuildAllCompleted, this, &BoundingBoxModifier::slotFinishBuildRep);
        m_pSceneGenerator->CreateSceneSegment(m_model, m_pModelSegment);
        m_pSceneGenerator->StartBuildGeometry();
    }

    SceneSegment* pRootSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pRootSegment != nullptr);
    boundingBoxRep()->SetSceneSegment(pRootSegment);
    pRootSegment->AddSegment(m_pBoundingBoxSegment);

    boundingBoxRep()->SetFormatPrecision(AxisOrientationX, 1);
    boundingBoxRep()->SetFormatPrecision(AxisOrientationY, 1);
    boundingBoxRep()->SetFormatPrecision(AxisOrientationZ, 1);

    boundingBoxRep()->SetColorLabels(AxisOrientationX, Color(0, 0, 0));
    boundingBoxRep()->SetColorLabels(AxisOrientationY, Color(0, 0, 0));
    boundingBoxRep()->SetColorLabels(AxisOrientationZ, Color(0, 0, 0));

    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
BoundingBoxModifier::~BoundingBoxModifier()
{
    VSN_ASSERT(m_pSceneGenerator == nullptr);
}

//-----------------------------------------------------------------------------
// 
// ---
BoundingBoxRep* BoundingBoxModifier::boundingBoxRep() const
{
    return static_cast<BoundingBoxRep*>(m_pBoundingBoxSegment->GetSegmentData()->
        GetDataReference()->GetRepresentation());
}

//-----------------------------------------------------------------------------
// 
// ---
double BoundingBoxModifier::boundingBoxEdgeWidth() const
{
    return boundingBoxRep()->GetBoundingBoxEdgeWidth();
}

//-----------------------------------------------------------------------------
// 
// ---
double BoundingBoxModifier::axisWidth(AxisOrientation orientation) const
{
    return boundingBoxRep()->GetAxisThickness(orientation);
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::slotFinishBuildRep()
{
    VSN_DELETE_AND_NULL(m_pSceneGenerator);
    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::testVisibleNode()
{
    int index = 0;
    SceneSegment* pRootSegment = sceneContent()->GetRootSegment();
    auto lst = pRootSegment->GetChildSegments();
    for (auto it = lst.begin(); it != lst.end(); ++it)
    {
        SceneSegment* seg = (*it);
        if (index == 1 /*&& index <= 22*/) // 26 - last Node
            seg->SetVisible(!seg->IsVisible());
        index++;
    }
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleBoundingBoxChanged(bool visible)
{
#if 0
    testVisibleNode();
#else
    boundingBoxRep()->SetVisibleBoundingBox(visible);
#endif
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::widthBoundingBoxChanged(double val)
{
    float size = static_cast<float>(val);
    boundingBoxRep()->SetBoundingBoxEdgeWidth(size);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::widthXAxisChanged(double val)
{
    float size = static_cast<float>(val);
    boundingBoxRep()->SetAxisThickness(AxisOrientationX, size);
    boundingBoxRep()->SetSegmentSize(AxisOrientationX, size * 3.0f);
    boundingBoxRep()->SetTipSize(AxisOrientationX, size * 0.5f);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::widthYAxisChanged(double val)
{
    float size = static_cast<float>(val);
    boundingBoxRep()->SetAxisThickness(AxisOrientationY, size);
    boundingBoxRep()->SetSegmentSize(AxisOrientationY, size * 3.0f);
    boundingBoxRep()->SetTipSize(AxisOrientationY, size * 0.5f);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::widthZAxisChanged(double val)
{
    float size = static_cast<float>(val);
    boundingBoxRep()->SetAxisThickness(AxisOrientationZ, size);
    boundingBoxRep()->SetSegmentSize(AxisOrientationZ, size * 3.0f);
    boundingBoxRep()->SetTipSize(AxisOrientationZ, size * 0.5f);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::fontSizeXAxisChanged(int val)
{
    uint size = static_cast<int>(val);
    boundingBoxRep()->SetFontSizeLabels(AxisOrientationX, size);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::fontSizeYAxisChanged(int val)
{
    uint size = static_cast<int>(val);
    boundingBoxRep()->SetFontSizeLabels(AxisOrientationY, size);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::fontSizeZAxisChanged(int val)
{
    uint size = static_cast<int>(val);
    boundingBoxRep()->SetFontSizeLabels(AxisOrientationZ, size);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleXChanged(bool visible)
{
    boundingBoxRep()->SetVisibleAxis(AxisOrientationX, visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleYChanged(bool visible)
{
    boundingBoxRep()->SetVisibleAxis(AxisOrientationY, visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleZChanged(bool visible)
{
    boundingBoxRep()->SetVisibleAxis(AxisOrientationZ, visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleLabelsXChanged(int visible)
{
    boundingBoxRep()->SetVisibleLabels(AxisOrientationX, !!visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleLabelsYChanged(int visible)
{
    boundingBoxRep()->SetVisibleLabels(AxisOrientationY, !!visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleLabelsZChanged(int visible)
{
    boundingBoxRep()->SetVisibleLabels(AxisOrientationZ, !!visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleTipsXChanged(int visible)
{
    boundingBoxRep()->SetVisibleTips(AxisOrientationX, !!visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleTipsYChanged(int visible)
{
    boundingBoxRep()->SetVisibleTips(AxisOrientationY, !!visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::visibleTipsZChanged(int visible)
{
    boundingBoxRep()->SetVisibleTips(AxisOrientationZ, !!visible);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::autoOriginXChanged(int state)
{
    boundingBoxRep()->SetAutoAdjustOrigin(AxisOrientationX, !!state);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::autoOriginYChanged(int state)
{
    boundingBoxRep()->SetAutoAdjustOrigin(AxisOrientationY, !!state);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::autoOriginZChanged(int state)
{
    boundingBoxRep()->SetAutoAdjustOrigin(AxisOrientationZ, !!state);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::reversedXChanged(int enabled)
{
    boundingBoxRep()->SetReversedAxis(AxisOrientationX, !!enabled);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::reversedYChanged(int enabled)
{
    boundingBoxRep()->SetReversedAxis(AxisOrientationY, !!enabled);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::reversedZChanged(int enabled)
{
    boundingBoxRep()->SetReversedAxis(AxisOrientationZ, !!enabled);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::segmentCountXChanged(int val)
{
    boundingBoxRep()->SetSegmentCount(AxisOrientationX, val);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::segmentCountYChanged(int val)
{
    boundingBoxRep()->SetSegmentCount(AxisOrientationY, val);
    update();
}

//-----------------------------------------------------------------------------
// 
// ---
void BoundingBoxModifier::segmentCountZChanged(int val)
{
    boundingBoxRep()->SetSegmentCount(AxisOrientationZ, val);
    update();
}
