#include "propertyeditor.h"
#include <QVBoxLayout>
#include <QToolBar>

#include <attr_product.h>

#include "variantproperty.h"
#include <last.h>

//-----------------------------------------------------------------------------
//
// ---
PropertyEditorWidget::PropertyEditorWidget()
    : m_stackedWidget(new QStackedWidget)
    , m_propertyManager(new VariantPropertyManager(this))
{
//    QToolBar* toolBar = new QToolBar;

    m_treeBrowser = new TreePropBrowser(m_stackedWidget);
    m_treeBrowser->setRootIsDecorated(false);
    m_treeBrowser->setPropertiesWithoutValueMarked(true);
    m_treeBrowser->setResizeMode(TreePropBrowser::Interactive);
    m_treeIndex = m_stackedWidget->addWidget(m_treeBrowser);

    QVBoxLayout* layout = new QVBoxLayout(this);
//    layout->addWidget(toolBar);
//    layout->addWidget(m_classLabel);
    layout->addSpacerItem(new QSpacerItem(0, 1));
    layout->addWidget(m_stackedWidget);
    layout->setContentsMargins(QMargins());
    layout->setSpacing(0);

    m_treeFactory = new VariantEditorFactory(this);
    VariantPropertyManager* variantManager = m_propertyManager;
    m_treeBrowser->setFactoryForManager(variantManager, m_treeFactory);

/*
    VariantPropertyManager* propertyManager = new VariantPropertyManager(this);
    VariantEditorFactory* editorFactory = new VariantEditorFactory(this);
    m_treeBrowser->setFactoryForManager(propertyManager, editorFactory);

    VariantProperty* groupProperty = propertyManager->addProperty(VariantPropertyManager::groupTypeId(), "Group Proba_1");
    m_treeBrowser->addProperty(groupProperty);
    VariantProperty* prop = propertyManager->addProperty(1, "Test_1");
    groupProperty->addSubProperty(prop);
    prop = propertyManager->addProperty(6, "Test_2");
    groupProperty->addSubProperty(prop);

    groupProperty = propertyManager->addProperty(VariantPropertyManager::groupTypeId(), "Group Proba_2");
    m_treeBrowser->addProperty(groupProperty);
    prop = propertyManager->addProperty(2, "Test_1");
    groupProperty->addSubProperty(prop);
    prop = propertyManager->addProperty(6, "Test_2");
    groupProperty->addSubProperty(prop);
    prop = propertyManager->addProperty(10, "Test_3");
    groupProperty->addSubProperty(prop);
*/
}

//-----------------------------------------------------------------------------
//
// ---
PropertyEditorWidget::~PropertyEditorWidget()
{
    delete m_stackedWidget;
}

//-----------------------------------------------------------------------------
//
// ---
void PropertyEditorWidget::slotModelChanged(ModelEditor* editor)
{
    MbModel* model = editor->model();
    VSN_ASSERT(model != nullptr);

    std::string name, author, organization, comment;
    std::vector< MbAttribute* > attributes;
    model->GetAttributes(attributes, at_ProductAttribute, at_PersonOrganizationInfo);

    bool result = !attributes.empty();
    if (result)
    {
        MbPersonOrganizationInfo* stppo = static_cast<MbPersonOrganizationInfo*>(attributes[0]);
        c3d::string_t person = stppo->NameOneLine(), org = stppo->OrganizationOneLine();
        author = c3d::ToSTDstring(person);
        organization = c3d::ToSTDstring(org);
        VSN_ASSERT(false);
    }
    else
    { 
        std::vector<MbAttribute*> attributes;
        model->GetAttributes(attributes, at_StringAttribute, at_ProductInfo);
        bool result = !attributes.empty();
        if (result)
        {
            if (MbProductInfo* productInfo = static_cast<MbProductInfo*>(attributes.at(0)))
            {
                attributes = attributes;
            }
        }
    }
/*
    author = tr("Author").toStdString();
    VariantProperty* groupProperty = m_propertyManager->addProperty(VariantPropertyManager::groupTypeId(), "Model");
    m_treeBrowser->addProperty(groupProperty);
    VariantProperty* prop = m_propertyManager->addProperty(10, author.c_str());
    prop->setValue(tr("undefined"));
    groupProperty->addSubProperty(prop);
*/
    author = tr("Author").toStdString();
    VariantProperty* groupProperty = m_propertyManager->addProperty(VariantPropertyManager::groupTypeId(), "Model");
    m_treeBrowser->addProperty(groupProperty);
    VariantProperty* prop = m_propertyManager->addProperty(10, author.c_str());
    prop->setValue(tr("undefined"));
    groupProperty->addSubProperty(prop);

    organization = tr("Organization").toStdString();
    prop = m_propertyManager->addProperty(10, organization.c_str());
    prop->setValue(tr("undefined"));
    groupProperty->addSubProperty(prop);

    comment = tr("Comment").toStdString();
    prop = m_propertyManager->addProperty(10, comment.c_str());
    prop->setValue(tr("undefined"));
    groupProperty->addSubProperty(prop);

/*
    VariantProperty* groupProperty = m_propertyManager->addProperty(VariantPropertyManager::groupTypeId(), "Group Proba_1");
    m_treeBrowser->addProperty(groupProperty);
    VariantProperty* prop = m_propertyManager->addProperty(1, "Test_1");
    groupProperty->addSubProperty(prop);
    prop = m_propertyManager->addProperty(6, "Test_2");
    groupProperty->addSubProperty(prop);

    groupProperty = m_propertyManager->addProperty(VariantPropertyManager::groupTypeId(), "Group Proba_2");
    m_treeBrowser->addProperty(groupProperty);
    prop = m_propertyManager->addProperty(2, "Test_1");
    groupProperty->addSubProperty(prop);
    prop = m_propertyManager->addProperty(6, "Test_2");
    groupProperty->addSubProperty(prop);
    prop = m_propertyManager->addProperty(10, "Test_3");
    groupProperty->addSubProperty(prop);
*/
}

