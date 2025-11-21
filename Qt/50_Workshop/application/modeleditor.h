#ifndef __VSN_MODELEDITOR_H
#define __VSN_MODELEDITOR_H

#include <model_entity.h>

#include <vsn_object.h>
#include <vsn_string.h>
#include <vsn_global.h>

using namespace VSN;

/* ModelEditor */
class ModelEditor : public Object
{
    VSN_OBJECT(ModelEditor)
public:
    ModelEditor();
    ~ModelEditor();
public:
    inline MbModel* model() const;
    void setModel(MbModel* model);

    String productAttribute() const;
public:
    VSN_SIGNAL(Public, modelChanged, void modelChanged(ModelEditor* editor), editor)
private:
    MbModel* m_model;
private:
    VSN_DISABLE_COPY(ModelEditor);
};

inline MbModel* ModelEditor::model() const
{ return m_model; }

#endif // __VSN_MODELEDITOR_H
