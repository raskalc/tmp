#ifndef __SELECTION_H
#define __SELECTION_H

#include <QColorDialog>
#include <QResizeEvent>
#include <QFile>
#include <QActionGroup>
#include <QPushButton>
#include <QTableWidget>
#include <qt_openglwidget.h>

#include <model_entity.h>
#include <scenegenerator.h>
#include "graphtree.h"

#define OTHER_METHOD_1 0
#define OTHER_METHOD_2 0

using namespace VSN;

/*ColorButton*/
class ColorButton : public QPushButton
{
    Q_OBJECT
public:
    ColorButton(QWidget* parent);
public Q_SLOTS :
    void chooseColor();
    void setColor(const QColor& clr);
Q_SIGNALS:
    void colorChanged(const QColor& color);
private:
    QColor m_color;
};

/* Selection */
class Selection : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    explicit Selection();
    virtual ~Selection();
public:
    bool isValid() const;
    QColor highlightColor() const;
    QColor selectionColor() const;
    GraphTreeView* createGeometryList(QWidget* parent);
    inline void setGroupFilter(QActionGroup* groupFilter);
    inline void setVisionTable(QTableWidget* visionTable);
    inline void setMathTable(QTableWidget* mathTable);
protected:
    virtual void initializeGL();
    void loadFile();
    void updateActionCheckFilter();
protected:
    void slotFinishBuildRep();
    void slotItemSelectModified();
    void slotStartArea(bool& bAllow);
    void slotFinishArea();
public Q_SLOTS:
    void slotSelectByRectTriggered();
    void slotFilterTriggered(QAction*);
    void slotHighlightColor(const QColor& clr);
    void slotSelectionColor(const QColor& clr);
    void slotDynamicHighlighting(int state);
protected Q_SLOTS:
    void currentItemChanged(QTreeWidgetItem* current, QTreeWidgetItem* previous);
    void itemChanged(QTreeWidgetItem* item);
protected:
    virtual void mouseMoveEvent(QMouseEvent *event);
private:
    SPtr<MbModel> m_pModel;
    SceneGenerator* m_pSceneGenerator;
    GraphTreeView* m_pTreeWidget;
    SelectionManagerPtr m_ptrSelectManager;
    PrFindSelectArea* m_pFindArea;
    QActionGroup* m_pGroupFilter;
    QTableWidget* m_pVisionTable;
    QTableWidget* m_pMathTable;
    QCursor m_curEdge;
    QCursor m_curFace;
    QCursor m_curVertex;
    QCursor m_curPoint;
};

// ---
inline void Selection::setGroupFilter(QActionGroup* groupFilter)
{ m_pGroupFilter = groupFilter; }

// ---
inline void Selection::setVisionTable(QTableWidget* visionTable)
{ m_pVisionTable = visionTable; }

// ---
inline void Selection::setMathTable(QTableWidget* mathTable)
{ m_pMathTable = mathTable; }

#endif // __SELECTION_H
