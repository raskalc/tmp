#include "pixelculling.h"
#include <QFileDialog>
#include <vsn_geomsamples.h>
#include <qlogging.h>
#include <last.h>

//-----------------------------------------------------------------------------
// 
// ---
static float getRandomRange(float limMin, float limMax)
{
    float randValue = static_cast<float>(rand()) / RAND_MAX;
    return limMin + (limMax - limMin) * randValue;
}

//-----------------------------------------------------------------------------
// 
// ---
PixelCulling::PixelCulling(QWidget* pParent)
    : QtOpenGLSceneWidget(pParent)
    , m_valMinSize(0)
{
    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
// 
// ---
int PixelCulling::minimumObjectSize() const
{
    return viewport()->GetPixelCullingSize();
}

//-----------------------------------------------------------------------------
// 
// ---
void PixelCulling::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetPosition(MbCartPoint3D(0.0, 0.0, 500.0));
    m_valMinSize = minimumObjectSize();
    emit valueSizeChanged(m_valMinSize);
    mainLight()->SetDoubleSided(false);
    GlobalFlags::SetFaceCulling(CullFaces::Back);
    createScene();
}

//----------------------------------------------------------------------------
// 
// ---
void PixelCulling::slotMinimumObjectSizeChanged(int val)
{
    viewport()->SetPixelCullingSize(val);
    update();
}

//----------------------------------------------------------------------------
// 
// ---
void PixelCulling::slotEnablePixelCullingChanged(bool enable)
{
    GlobalFlags::SetPixelCullingEnabled(enable);
    if (!enable)
        m_valMinSize = minimumObjectSize();
    viewport()->SetPixelCullingSize(enable ? m_valMinSize : 0);
    emit valueSizeChanged(enable ? m_valMinSize : 0);
    update();
}

//----------------------------------------------------------------------------
// 
// ---
void PixelCulling::slotOrientedBoundBoxChanged(int state)
{
    GlobalFlags::SetPixelCullingOrientedBoundBox(state == Qt::Checked);
}

//----------------------------------------------------------------------------
// 
// ---
void PixelCulling::createScene()
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != NULL);

    const float limMin = -125.0f;
    const float limMax = 125.0f;
    for (int i = 0; i < 200; ++i)
    {
        float side = getRandomRange(1.0f, 10.0f);
        SceneSegment* pNewSegment = new SceneSegment(GeometryFactory::Instance()->CreateBox(side, side, side));
        pNewSegment->GetTransform().Move(Vector3DF(getRandomRange(limMin, limMax), 
            getRandomRange(limMin, limMax), getRandomRange(limMin, limMax)));
        pTopSegment->AddSegment(pNewSegment);
    }
}

