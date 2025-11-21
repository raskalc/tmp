#ifndef __LOCATORS_H
#define __LOCATORS_H

#include <QActionGroup>
#include <QPushButton>
#include <QTableWidget>

#include <surface.h>
#include <space_instance.h>

#include <qt_openglwidget.h>
#include <vsn_spheregeometry.h>
#include <vsn_gridgeometry.h>

using namespace VSN;

class LocatorsProcess;
/* Locators */
class Locators : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(Locators)
public:
    explicit Locators();
    virtual ~Locators();
public:
    bool isValid() const;
protected:
    virtual void initializeGL();
protected:
    QPixmap paintPixmap(int size, QColor c) const;
    QCursor bitmapCursor(int size) const;
Q_SIGNALS:
    void valueLocXChanged(const QString& x);
    void valueLocYChanged(const QString& y);

    void valueConvertXChanged(const QString& x);
    void valueConvertYChanged(const QString& y);
    void valueConvertZChanged(const QString& z);
public:
    VSN_SLOT(Public, valueLocXYChanged, void valueLocXYChanged(const PointI& pnt))
    VSN_SLOT(Public, valueConvertXYZChanged, void valueConvertXYZChanged(const MbCartPoint3D& pnt))
public Q_SLOTS:
    void slotLocatorChenged(int);
protected:
    virtual void mouseMoveEvent(QMouseEvent *event);
private:
    MbCartPoint3D m_pnt;
    LocatorsProcess* m_pLocProcess;
    QCursor m_curEdge;
    QCursor m_curFace;
    QCursor m_curVertex;
    QCursor m_curPoint;
};



/* CursorGeometry */
class CursorGeometry : public SphereGeometry
{
public:
    // Default constructor
    CursorGeometry(double radius)
        : SphereGeometry(radius)
    {
        if (Material* pMaterial = GetHeadMaterial())
            pMaterial->SetDiffuse(Color(255, 216, 0));
    }
    virtual ~CursorGeometry()
    {}
protected:
    // Draw a sphere with OpenGL.
    virtual void OpenGLDraw(const RenderState& state) final
    {
        bool bSaveAllowLighting = OpenGLContextInterface::GetCurrentContext()->oglAllowLighting(false);
        SphereGeometry::OpenGLDraw(state);
        OpenGLContextInterface::GetCurrentContext()->oglAllowLighting(bSaveAllowLighting);
    }
};


/* SnapGridRep */
class AbsSnapdRep
{
public:
//    AbsSnapdRep() {}
    virtual ~AbsSnapdRep() {}
public:
    virtual MbCartPoint3D CoordinateCorrection(const MbCartPoint3D&, double eps = Math::LengthEps) const = 0;
};


/* SnapGridRep */
class SnapGridRep : public AbsSnapdRep
{
public:
    SnapGridRep(const GridGeometry* pGridGeometry) : m_pGridGeometry(pGridGeometry){}
public:
    virtual MbCartPoint3D CoordinateCorrection(const MbCartPoint3D& pnt, double eps) const final
    {
        return m_pGridGeometry->AroundMinor(pnt, eps);
    }
public:
    const GridGeometry* m_pGridGeometry;
};

/* SnapGridRep */
class SnapSurfaceRep : public AbsSnapdRep
{
public:
    SnapSurfaceRep(const MbSpaceInstance* pSurface) : m_pSurface(pSurface)
    {
        m_pSurface->GetBasisPoints(m_data);
    }
public:
    virtual MbCartPoint3D CoordinateCorrection(const MbCartPoint3D& pnt, double eps) const final
    {
        eps = 6.0;
        MbCartPoint3D result(pnt);
        for (size_t i = 0, count = m_data.ShareCount(); count > i; ++i)
        {
            MbCartPoint3D point;
            if (m_data.GetShare(i, point))
            {
                double value = result.DistanceToPoint(point);
                if (value < eps)
                {
                    result.Init(point);
                    break;
                }
            }
        }
        return result;
    }
public:
    const MbSpaceInstance* m_pSurface;
    MbControlData3D m_data;
};


/* LocatorsProcess */
class SnapContainer : public Object
{
    VSN_OBJECT(SnapContainer)
public:
    SnapContainer(Object* parent = nullptr);
    ~SnapContainer();
public:
    void AddGeometryRep(GeometryRep* pGeometryRep);
    void ClearGeometryRep();
public:
    MbCartPoint3D CoordinateCorrection(const MbCartPoint3D& pnt, double eps = Math::LengthEps) const;
protected:
    std::list<AbsSnapdRep*> m_lstSnapPoints;
};


/* LocatorsProcess */
class LocatorsProcess : public Essence
{
    VSN_OBJECT(LocatorsProcess)
public:
    enum TypeLoc
    {
        Model,
        Plane,
        Surface,
    };
public:
    LocatorsProcess(Locators* pSceneWidget, Node* pParent);
    virtual ~LocatorsProcess();
public:
    void UpdateScene(LocatorsProcess::TypeLoc type);
public:
    VSN_SIGNAL(Public, valueLocXYChanged, void valueLocXYChanged(const PointI& pnt), pnt)
    VSN_SIGNAL(Public, valueConvertXYZChanged, void valueConvertXYZChanged(const MbCartPoint3D& pnt), pnt)
protected:
    VSN_SLOT(Protected, slotMouseMove, void slotMouseMove(MouseEventObject* pMouse))
protected:
    Locators* m_pSceneWidget;
    MouseDevice* m_pMouseDevice;        ///< data processing device
    MouseEventHandler* m_pMouseHandler; ///< device event handler
    AbsCoordLocator* m_pCoordLocator;
    SnapContainer* m_pSnapContainer;
    SceneSegment* m_pSceneSegment;
    SceneSegment* m_pCursorSegment;
    MbCartPoint3D m_oldpnt;
};


#endif // __LOCATORS_H
