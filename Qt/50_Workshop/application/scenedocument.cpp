#include "scenedocument.h"

#include <last.h>

/* SceneDocument */
SceneDocument::SceneDocument(QObject* parent)
    : QObject(parent)
    , m_modified(false)
    , m_model(new MbModel)
{
}

//----------------------------------------------------------------------------
// 
// ---
SceneDocument::~SceneDocument()
{
}

//----------------------------------------------------------------------------
// 
// ---
void SceneDocument::setModified(bool m)
{
    if (m == m_modified)
        return;
    m_modified = m;
    emit modificationChanged(m_modified);
}

//----------------------------------------------------------------------------
// 
// ---
void SceneDocument::contentsModelChanged()
{
    bool m = /*undoEnabled ? (modifiedState != undoState) :*/ true;
    if (m_modified != m) 
    {
        m_modified = m;
        emit modificationChanged(m_modified);
    }
    emit contentsChanged();
}
