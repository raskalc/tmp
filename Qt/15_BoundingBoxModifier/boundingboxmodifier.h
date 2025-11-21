#ifndef __VSN_BOUNDINGBOXMODIFIER_H
#define __VSN_BOUNDINGBOXMODIFIER_H

#include <model_entity.h>
#include <qt_openglwidget.h>
#include <scenegenerator.h>
#include <last.h>

using namespace VSN;

namespace VSN {
    class SphereRepresentation;
} // namespace VSN

///////////////////////////////////////////////////////////////////////////////
// 
//
///////////////////////////////////////////////////////////////////////////////
class BoundingBoxModifier : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit BoundingBoxModifier(QWidget* parent = nullptr);
    virtual ~BoundingBoxModifier();
public:
    BoundingBoxRep* boundingBoxRep() const;
    double boundingBoxEdgeWidth() const;
    double axisWidth(AxisOrientation orientation) const;
public slots:
    void visibleBoundingBoxChanged(bool visible);
    void widthBoundingBoxChanged(double val);

    void widthXAxisChanged(double val);
    void widthYAxisChanged(double val);
    void widthZAxisChanged(double val);

    void fontSizeXAxisChanged(int val);
    void fontSizeYAxisChanged(int val);
    void fontSizeZAxisChanged(int val);

    void visibleXChanged(bool);
    void visibleYChanged(bool);
    void visibleZChanged(bool);

    void visibleLabelsXChanged(int);
    void visibleLabelsYChanged(int);
    void visibleLabelsZChanged(int);

    void visibleTipsXChanged(int);
    void visibleTipsYChanged(int);
    void visibleTipsZChanged(int);

    void autoOriginXChanged(int);
    void autoOriginYChanged(int);
    void autoOriginZChanged(int);

    void reversedXChanged(int);
    void reversedYChanged(int);
    void reversedZChanged(int);

    void segmentCountXChanged(int);
    void segmentCountYChanged(int);
    void segmentCountZChanged(int);
private:
    virtual void initializeGL();
protected:
    void slotFinishBuildRep();
    void testVisibleNode();
private:
    SPtr<MbModel> m_model;
    SceneGenerator* m_pSceneGenerator;
    SceneSegment* m_pModelSegment;
    SceneSegment* m_pBoundingBoxSegment;
private:
    Q_DISABLE_COPY(BoundingBoxModifier)
};

#endif // __VSN_BOUNDINGBOXMODIFIER_H
