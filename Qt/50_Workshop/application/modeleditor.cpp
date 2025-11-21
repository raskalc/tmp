#include "modeleditor.h"
#include <attr_product.h>
#include <last.h>

//-----------------------------------------------------------------------------
//
// ---
ModelEditor::ModelEditor()
    : m_model(nullptr)
{
}

//-----------------------------------------------------------------------------
//
// ---
ModelEditor::~ModelEditor()
{
    ::ReleaseItem(m_model);
}

//-----------------------------------------------------------------------------
//
// ---
void ModelEditor::setModel(MbModel* model)
{
    if (m_model == model)
        return;

    if (m_model != model)
        ::ReleaseItem(m_model);

    m_model = model;

    emit modelChanged(this);

    if (m_model != nullptr)
        ::AddRefItem(m_model);
}

//-----------------------------------------------------------------------------
//
// ---
String ModelEditor::productAttribute() const
{
    std::vector<MbAttribute*> attrib;
    m_model->GetAttributes(attrib, at_ProductAttribute, at_ProductInfo);
    if (!attrib.empty())
    {
        MbProductInfo* prod = static_cast<MbProductInfo*>(attrib[0]);
        c3d::string_t sId, sName, sDescr;
        prod->GetData(sId, sName, sDescr);
        return String(sName.c_str());
    }
    return String();
}

