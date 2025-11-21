#ifndef __VSN_GROUPGEOMETRY_H
#define __VSN_GROUPGEOMETRY_H

#include <QListWidget>
#include <model_entity.h>
#include <vsn_prcamerazoombox.h>
#include <vsn_mathgroupgeometry.h>
#include <vsn_mathgrouprepresentation.h>

#include <qt_openglwidget.h>

using namespace VSN;


/* ListGroupGeometryItem */
class ListGroupGeometryItem : public QListWidgetItem
{
public:
    explicit ListGroupGeometryItem(SceneSegment* pSegModel, MathGroupItem* pData)
        : QListWidgetItem()
        , m_pSegModel(pSegModel)
        , m_pData(pData)
    {
        WString str = m_pData->GetText();
        if (str.IsEmpty())
            str = WString("Solid");
        setText(QString::fromWCharArray(str.c_str()));
        setIcon(QIcon(":/res/filterbody24x24.png"));
        setCheckState(Qt::Checked);
    }
public:
    SceneSegment* segmentModel() const 
    { return m_pSegModel; }
    MathGroupItem* dataItem() const
    { return m_pData; }
protected:
    SceneSegment* m_pSegModel;
    MathGroupItem* m_pData;
};

///////////////////////////////////////////////////////////////////////////////
//
//
///////////////////////////////////////////////////////////////////////////////
class GroupGeometry : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
    VSN_OBJECT(GroupGeometry)
public:
    explicit GroupGeometry(QWidget* parent = nullptr);
    virtual ~GroupGeometry();
public:
    enum ProcessType
    {
        ZoomBox = 1,
        Rotate  = 2,
    };
public:
    float GetSmoothTransitionDuration() const;
    QListWidget* createGeometryList(QWidget* parent);
    MathGroupRepresentation* groupRepresentation() const;
    int findItemTree(MathGroupItem* pItem) const;
public Q_SLOTS:
    void openModel();
    void saveModel();
    void setRenderingMode();
    void runProcessZoomBox();
    void addBody();
    void deleteBody();
    void changeColor();
    void rotationTypeChanged(int index);
    void slotSmoothTransitionChanged(bool state);
    void slotSmoothTransitionDurationChanged(double);
protected:
    void slotItemSelectModified();
    void slotCurrentItemsModified(std::list<SelectionItem*>& oldItems, std::list<SelectionItem*>& newItems);
private:
    virtual void initializeGL();
    void buildSceneFromModel(const MbItem* pItem, const MbMatrix3D& mx, MbPath& path, const WString& text);
    void loadSceneFromModel(const MbModel* pModel);
    void loadMergeAllFiles(const QStringList& files);
    void fillGeometryList();
Q_SIGNALS:
    void setZoomBoxChecked(bool);
    void setVisibleProgress(bool);
    void buildProgress(int);
    void setProgressRange(int minimum, int maximum);
    void resetProgress();
    void setAddBodyEnabled(bool);
    void setDeleteBodyEnabled(bool);
protected:
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
    void enterEvent(QEvent* event) override;
#else
    void enterEvent(QEnterEvent* event) override;
#endif
protected Q_SLOTS:
    void currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);
    void itemChanged(QListWidgetItem *item);
public:
    VSN_SLOT(Public, slotFinishBuildRep, void slotFinishBuildRep(Geometry* pGeometry))
    VSN_SLOT(Public, slotFinishProcessCamera, void slotFinishProcessCamera())
private:
    bool m_zoomToFit;
    MbModel* m_pModel;
    const MbItem* m_pSaveItem;
    MbMatrix3D m_saveMatrix3D;
    SceneSegment* m_pSegModel;
    PrCameraZoomBox* m_pProcessCamera;
    PrCameraComplexRotation* m_pProcessRotation;
    SelectionManagerPtr m_ptrSelectManager;
    QListWidget* m_pListWidget;
    ObjectList<const MbItem*> m_lstItem;
private:
    Q_DISABLE_COPY(GroupGeometry)
};

#endif // __VSN_GROUPGEOMETRY_H
