#ifndef __VSN_SCENEDOCUMENT_H
#define __VSN_SCENEDOCUMENT_H

#include <QObject>
#include <model_entity.h>

/* SceneDocument */
class SceneDocument : public QObject
{
    Q_OBJECT
public:
    explicit SceneDocument(QObject* parent = nullptr);
    ~SceneDocument();
public:
    inline SPtr<MbModel> model() const { return m_model; }
    inline bool isModified() const { return m_modified; }
    void contentsModelChanged();
Q_SIGNALS:
    void contentsChanged();
    void modificationChanged(bool m);
public Q_SLOTS:
    void setModified(bool m = true);
private:
    bool m_modified;
    SPtr<MbModel> m_model;
private:
    Q_DISABLE_COPY(SceneDocument)
};

#endif // __VSN_RESOURCE_H
