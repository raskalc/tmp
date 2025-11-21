#ifndef __ANNOTATIONS_H
#define __ANNOTATIONS_H

#include <QGroupBox>
#include <QComboBox>
#include <qlineedit.h>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QToolButton>
#include <qlabel.h>
#include <qcheckbox.h>
#include <assembly.h>
#include <model_entity.h>
#include <qt_openglwidget.h>
#include <vsn_dimensionrep.h>
#include <model.h>

using namespace VSN;

class SceneGenerator;
class InputProcessBase;
/* Properties */
class Properties : public QGroupBox
{
    Q_OBJECT
public:
    explicit Properties(const QString& strTitle, GeometryRep* dimensionRep, QWidget* parent = nullptr);
    virtual ~Properties();
Q_SIGNALS :
    void updateView();
    void destroyProp();
public Q_SLOTS :
    void textOrientationChanged(int);
    void vTextOrientationChanged(int);
    void hTextOrientationChanged(int);
    void textCommentChanged(const QString&);
    void textBorderChanged(int index);
    void enableChanged(int index);
    void enableScale(int index);
protected:
    DimensionRep* m_dimensionRep;
    CommentRep* m_commentRep;
    QComboBox* m_cbTextOrientation;
    QComboBox* m_cbTextVPosition;
    QComboBox* m_cbTextHPosition;
    QComboBox* m_cbSelect;
    QLineEdit* m_edit;
    QComboBox* m_cbTextborder;
    QToolButton* m_btnCancel;
    QCheckBox* m_chekAuto;
    QCheckBox* m_chekScalable;
    QLabel* m_pInfo;
};

/* Annotations */
class Annotations : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit Annotations();
    virtual ~Annotations();
public:
    enum State
    {
        Select,
        LinearDimension,
        AngleDimension,
        DiameterDimension,
        RadialDimension,
        Comment,
    };
public:
    bool isValid() const;
    void setMainLayout(QVBoxLayout* mainLayout);
    void updateButtons();
    void removePropertiesWidget();
    void slotItemSelectModified();
    void slotHoverModified(const InstSelectionItem& hoverItem, bool& bHover);
public:
    inline void setGroupFilter(QActionGroup* groupFilter);
protected:
    void clearProperties();
    MbCartPoint3D mapPointOnPlane(int x, int y, const MbPlane& pl) const;
protected:
    virtual void initializeGL();
protected:
    void slotFinishBuildRep();
    void loadFile();
    void updateActionCheckFilter();
Q_SIGNALS:
    void setCheckedSelect(bool);
    void setCheckedLinear(bool);
    void setCheckedAngle(bool);
    void setCheckedDiameter(bool);
    void setCheckedRadial(bool);
    void setCheckedComment(bool);
    void setSelectMode(int);
    void setDeleteEnabled(bool);
public Q_SLOTS :
    void stopBuildDimensions();
    void createLinearDimensions();
    void createAngleDimensions();
    void createDiameterDimensions();
    void createRadialDimensions();
    void createComment();
    void slotFilterTriggered(QAction*);
    void SelectModeChanged(int);
    void deleteObject();
private:
    bool CalculateIntersectionPoint(const MbItem* mbItem, MbCartPoint3D origin, MbVector3D vector, MbMatrix3D transformMatrix, MbCartPoint3D& point);
    void HandleClick(PickSelectionEvent pse);
protected:
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
private:
    SPtr<MbModel> m_pModel;
    SceneGenerator* m_pSceneGenerator;
    SelectionManagerPtr m_ptrSelectManager;
    State m_state;
    QVBoxLayout* m_mainLayout;
    Properties* m_properties;
    InputProcessBase* m_pPrCurent;
    NodeKey m_IdCurentSegment;
private:
    QActionGroup* m_pGroupFilter;
};

// ---
inline void Annotations::setGroupFilter(QActionGroup* groupFilter)
{
    m_pGroupFilter = groupFilter;
}

#endif // __ANNOTATIONS_H
