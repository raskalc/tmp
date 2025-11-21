#ifndef __MARKUP_H
#define __MARKUP_H

#include <qt_openglwidget.h>
#include <scenegenerator.h>
#include <vsn_process.h>
#include <cur_line_segment.h>
#include <vsn_markup.h>
#include <vsn_string.h>
#include <QTableWidget>
#include <QTime>

using namespace VSN;

class MarkerupWidget : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit MarkerupWidget(QWidget* parent = nullptr);
    virtual ~MarkerupWidget();
public:
    enum ProcessType
    {
        ZoomBox = 1,
        Rotate  = 2,
    };
public:
    void LineMarkUp(bool bValue);
    void RectMarkUp(bool bValue);
    void CircleMarkUp(bool bValue);
    void EllipsMarkUp(bool bValue);
    void PathMarkUp(bool bValue);
public:
    void CreateMarkUp();
    void Reset();
    void Delete();;
 public:
    void ImportSVG();
    void ExportSVG();
    void WriteInto();
 public:
    void slotCameraModified();
public slots:
    void ChangedSize(int nValue);
    void ChangeColor(const QColor& color);
public Q_SLOTS:
    void markupcurrentItemChanged(QTableWidgetItem* current, QTableWidgetItem* previous);
Q_SIGNALS:
    void setLineChecked(bool);
    void setRectChecked(bool);
    void setEllipsChecked(bool);
    void setCirclChecked(bool);
    void setPathChecked(bool);
    void setEnabledSaveSVG(bool);
    void setEnabledCreat(bool);
    void setEnabledDelete(bool);
public: 
    void setTabel(QTableWidget* pTabel);
    void fillTabel();
private:
    virtual void initializeGL() override;
private:
    void slotFinishBuildRep();
private:
    SPtr<MbModel> m_model;
    SceneGenerator* m_pSceneGenerator;
    PrMainMarkup* m_pPrMainMarkUp;
    QTableWidget* m_pTabel;
    Color m_clrMarker;
    int m_nSize;
    std::vector<QString> m_vectorTime;
    int m_nCurentIndex = -1;

    std::shared_ptr<ViewWidget> ptrItem;
private:
    Q_DISABLE_COPY(MarkerupWidget);
};

#endif // __MARKUP_H
