#ifndef __VSN_PROPERTYMANAGERPRIVATE_H
#define __VSN_PROPERTYMANAGERPRIVATE_H

#include <QObject>
#include <QSizePolicy>
#include <vsn_global.h>

/* MetaEnumWrapper */
class MetaEnumWrapper : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QSizePolicy::Policy policy READ policy)
public:
    QSizePolicy::Policy policy() const { return QSizePolicy::Ignored; }
private:
    MetaEnumWrapper(QObject* parent) : QObject(parent) {}
};


#endif /* __VSN_PROPERTYMANAGERPRIVATE_H */
