#ifndef __VSN_PROPERTYEDITOR_H
#define __VSN_PROPERTYEDITOR_H

//#include <model_entity.h>
//#include <vsn_string.h>
#include <QStackedWidget>

#include "treepropertybrowser.h"
#include "variantproperty.h"
#include "modeleditor.h"

#include <model_entity.h>
#include <vsn_object.h>
#include <vsn_global.h>

using namespace VSN;

/* PropertyEditorWidget */
class PropertyEditorWidget : public QWidget, public Object
{
    Q_OBJECT
    VSN_OBJECT(PropertyEditorWidget)
public:
    PropertyEditorWidget();
    ~PropertyEditorWidget();
public:
    VSN_SLOT(Public, slotModelChanged, void slotModelChanged(ModelEditor* editor))
private:
    VariantPropertyManager* m_propertyManager;
    VariantEditorFactory* m_treeFactory;

    TreePropBrowser* m_treeBrowser = nullptr;
    QStackedWidget* m_stackedWidget;
    int m_treeIndex = -1;
private:
    VSN_DISABLE_COPY(PropertyEditorWidget);
};


#endif // __VSN_PROPERTYEDITOR_H
