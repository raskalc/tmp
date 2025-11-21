#ifndef __VSN_BUTTONPROPERTYBROWSER_H
#define __VSN_BUTTONPROPERTYBROWSER_H

#include "propertybrowser.h"
#include <vsn_global.h>

class ButtonPropBrowserPrivate;
/* ButtonPropBrowser */
class ButtonPropBrowser : public AbsPropBrowser
{
    Q_OBJECT
public:
    ButtonPropBrowser(QWidget* parent = 0);
    ~ButtonPropBrowser();
public:
    void setExpanded(BrowserItem* item, bool expanded);
    bool isExpanded(BrowserItem* item) const;
Q_SIGNALS:
    void collapsed(BrowserItem* item);
    void expanded(BrowserItem* item);
protected:
    virtual void itemInserted(BrowserItem* item, BrowserItem* afterItem);
    virtual void itemRemoved(BrowserItem* item);
    virtual void itemChanged(BrowserItem* item);
private Q_SLOTS:
    void slotUpdate();
    void slotEditorDestroyed();
    void slotToggled(bool);
private:
    QScopedPointer<ButtonPropBrowserPrivate> d_ptr;
    VSN_DECLARE_PRIVATE(ButtonPropBrowser);
    VSN_DISABLE_COPY(ButtonPropBrowser);
};


#endif /* __VSN_BUTTONPROPERTYBROWSER_H */
