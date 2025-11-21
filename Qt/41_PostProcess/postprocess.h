#ifndef __VSN_GROUPGEOMETRY_H
#define __VSN_GROUPGEOMETRY_H

#include <QTableWidget>
#include <model_entity.h>

#include <vsn_postprocessing.h>
#include <vsn_prcamerazoombox.h>
#include <vsn_mathgroupgeometry.h>
#include <vsn_mathgrouprepresentation.h>
#include <qt_openglwidget.h>

using namespace VSN;

///////////////////////////////////////////////////////////////////////////////
//
//
///////////////////////////////////////////////////////////////////////////////
class PostProcess : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(PostProcess)
public:
    explicit PostProcess(QWidget* parent = nullptr);
    virtual ~PostProcess();
public:
    enum ProcessType
    {
        ZoomBox = 1,
        Rotate  = 2,
    };
public:
    MathGroupRepresentation* groupRepresentation() const;
    QTableWidget* createGeometryList(QWidget* parent);
public Q_SLOTS:
    void openModel();
    void saveModel();
private:
    virtual void initializeGL();
    void buildSceneFromModel(const MbItem* pItem, const MbMatrix3D& mx, const WString& text, uint& countGeom);
    void loadSceneFromModel(const MbModel* pModel);
    void loadMergeAllFile(const QString& fileName);
    void fillGeometryList();
Q_SIGNALS:
    void setZoomBoxChecked(bool);
    void setVisibleProgress(bool);
    void buildProgress(int);
    void setProgressRange(int minimum, int maximum);
    void resetProgress();
protected Q_SLOTS:
    void stateUniteVerticesChanged(int state);
public:
    VSN_SLOT(Public, slotFinishBuildRep, void slotFinishBuildRep())
private:
    bool m_bUniteVerProcess;
    ObjectVector<UniteVerticesProcess::InfoProcess> m_lstInfoProcess;
    SPtr<MbModel> m_ptrModel;
    SceneSegment* m_pSegModel;
    Process* m_pProcessCamera;
    QTableWidget* m_pTableListWidget;
private:
    Q_DISABLE_COPY(PostProcess)
};

#endif // __VSN_GROUPGEOMETRY_H
