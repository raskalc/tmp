#ifndef __VSN_VARIANTPROPERTY_H
#define __VSN_VARIANTPROPERTY_H

#include "propertybrowser.h"
#include <QtCore/QVariant>
#include <QtGui/QIcon>


typedef QMap<int, QIcon> IconMap;

class VariantPropertyManager;
/* VariantProperty */
class VariantProperty : public Property
{
public:
    ~VariantProperty();
public:
    QVariant value() const;
    QVariant attributeValue(const QString &attribute) const;
    int valueType() const;
    int propertyType() const;
    void setValue(const QVariant &value);
    void setAttribute(const QString &attribute, const QVariant &value);
protected:
    VariantProperty(VariantPropertyManager *manager);
private:
    friend class VariantPropertyManager;
    QScopedPointer<class QtVariantPropertyPrivate> d_ptr;
};

class VariantPropertyManagerPrivate;
/* VariantPropertyManager */
class VariantPropertyManager : public AbsPropertyManager
{
    Q_OBJECT
public:
    VariantPropertyManager(QObject *parent = 0);
    ~VariantPropertyManager();
public:
    virtual VariantProperty* addProperty(int propertyType, const QString& name = QString());

    int propertyType(const Property* property) const;
    int valueType(const Property* property) const;
    VariantProperty* variantProperty(const Property* property) const;

    virtual bool isPropertyTypeSupported(int propertyType) const;
    virtual int valueType(int propertyType) const;
    virtual QStringList attributes(int propertyType) const;
    virtual int attributeType(int propertyType, const QString& attribute) const;

    virtual QVariant value(const Property* property) const;
    virtual QVariant attributeValue(const Property* property, const QString& attribute) const;

    static int enumTypeId();
    static int flagTypeId();
    static int groupTypeId();
    static int iconMapTypeId();
public Q_SLOTS:
    virtual void setValue(Property* property, const QVariant& val);
    virtual void setAttribute(Property* property, const QString& attribute, const QVariant& value);
Q_SIGNALS:
    void valueChanged(Property *property, const QVariant &val);
    void attributeChanged(Property *property, const QString &attribute, const QVariant &val);
protected:
    virtual bool hasValue(const Property *property) const;
    QString valueText(const Property *property) const;
    QIcon valueIcon(const Property *property) const;
    virtual void initializeProperty(Property *property);
    virtual void uninitializeProperty(Property *property);
    virtual Property* createProperty();
private Q_SLOTS:
    void slotValueChanged(Property*, int);
    void slotRangeChanged(Property*, int, int);
    void slotSingleStepChanged(Property*, int);
    void slotValueChanged(Property*, double);
    void slotRangeChanged(Property*, double, double);
    void slotSingleStepChanged(Property*, double);
    void slotDecimalsChanged(Property*, int);
    void slotValueChanged(Property*, bool);
    void slotValueChanged(Property*, const QString&);
    void slotRegExpChanged(Property*, const QRegularExpression&);
    void slotValueChanged(Property*, const QDate&);
    void slotRangeChanged(Property*, const QDate&, const QDate&);
    void slotValueChanged(Property*, const QTime&);
    void slotValueChanged(Property*, const QDateTime&);
    void slotValueChanged(Property*, const QKeySequence&);
    void slotValueChanged(Property*, const QChar&);
    void slotValueChanged(Property*, const QLocale&);
    void slotValueChanged(Property*, const QPoint&);
    void slotValueChanged(Property*, const QPointF&);
    void slotValueChanged(Property*, const QSize&);
    void slotRangeChanged(Property*, const QSize&, const QSize&);
    void slotValueChanged(Property*, const QSizeF&);
    void slotRangeChanged(Property*, const QSizeF&, const QSizeF&);
    void slotValueChanged(Property*, const QRect&);
    void slotConstraintChanged(Property*, const QRect&);
    void slotValueChanged(Property*, const QRectF&);
    void slotConstraintChanged(Property*, const QRectF&);
    void slotValueChanged(Property*, const QColor&);
    void slotEnumNamesChanged(Property*, const QStringList&);
    void slotEnumIconsChanged(Property*, const QMap<int, QIcon>&);
    void slotValueChanged(Property*, const QSizePolicy&);
    void slotValueChanged(Property*, const QFont&);
    void slotValueChanged(Property*, const QCursor&);
    void slotFlagNamesChanged(Property*, const QStringList&);

    void slotPropertyInserted(Property*, Property*, Property*);
    void slotPropertyRemoved(Property*, Property*);
private:
    QScopedPointer<class VariantPropertyManagerPrivate> d_ptr;
    VSN_DECLARE_PRIVATE(VariantPropertyManager);
    VSN_DISABLE_COPY(VariantPropertyManager);
};

class VariantEditorFactoryPrivate;
/* VariantEditorFactory */
class VariantEditorFactory : public AbsEditorFactory<VariantPropertyManager>
{
    Q_OBJECT
public:
    VariantEditorFactory(QObject* parent = nullptr);
    ~VariantEditorFactory();
protected:
    void connectPropertyManager(VariantPropertyManager* manager);
    QWidget* createEditor(VariantPropertyManager* manager, Property* property, QWidget* parent);
    void disconnectPropertyManager(VariantPropertyManager* manager);
private:
    QScopedPointer<class VariantEditorFactoryPrivate> d_ptr;
    VSN_DECLARE_PRIVATE(VariantEditorFactory);
    VSN_DISABLE_COPY(VariantEditorFactory);
};

#endif /* __VSN_VARIANTPROPERTY_H */
