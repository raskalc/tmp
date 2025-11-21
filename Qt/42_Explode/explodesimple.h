#ifndef __VSN_EXPLODESIMPLE_H
#define __VSN_EXPLODESIMPLE_H

#include <vsn_explodedispatcher.h>
#include <QTabWidget>

class ExplodeWidget;
class QSlider;
class QLabel;
class QVBoxLayout;

using namespace VSN;

/* ExplodeSimple */
class ExplodeSimple : public QObject
{
    Q_OBJECT
public:
    explicit ExplodeSimple(ExplodeWidget* pExplodeWidget);
    virtual ~ExplodeSimple();
public:
    void init(SceneSegment* pSegmModel);
    QTabWidget* createTabWidget();
private:
    void initWidgets();
    void setParameter(const ExplodeDispatcher::ControlParameterType paramType, const Variant& data);
    void update();
    void updateWidgetValues(QWidget* wdg, const ExplodeParameterValues& paramValues);
    void updateLabelText(QLabel* label, const ExplodeDispatcher::ControlParameterType& param);
    std::pair<QSlider*, QLabel*> createSliderWithLabel(const ExplodeDispatcher::ControlParameterType param, const char* labelName, QVBoxLayout* vLayout);
    ExplodeDispatcher::ControlParameterType GetParameterType(const QObject* widg) const;
    void slidersExplodeValueChanged(const int value);
private:
    ExplodeDispatcher m_explodeDispatcher;
    ExplodeWidget* m_pExplodeWidget = nullptr;
    SceneSegment* m_pSegmModel      = nullptr;
    QTabWidget* m_tabWidget         = nullptr;
    QLabel* m_labelLevel            = nullptr;
    std::map<ExplodeDispatcher::ControlParameterType, QWidget*> m_widgetsMap;
    std::vector<ExplodeDispatcher::ControlParameterType> m_parametersForUpdateGUI;
};

#endif // __VSN_EXPLODESIMPLE_H