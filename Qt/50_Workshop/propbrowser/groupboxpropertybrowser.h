#ifndef __VSN_GROUPBOXPROPERTYBROWSER_H
#define __VSN_GROUPBOXPROPERTYBROWSER_H

#include "propertybrowser.h"
#include <vsn_global.h>

class GroupBoxPropBrowserPrivate;
/* GroupBoxPropBrowser */
class GroupBoxPropBrowser : public AbsPropBrowser
{
    Q_OBJECT
public:
    GroupBoxPropBrowser(QWidget *parent = 0);
    ~GroupBoxPropBrowser();
protected:
    virtual void itemInserted(BrowserItem *item, BrowserItem *afterItem);
    virtual void itemRemoved(BrowserItem *item);
    virtual void itemChanged(BrowserItem *item);
private Q_SLOTS:
    void slotUpdate();
    void slotEditorDestroyed();
private:
    QScopedPointer<GroupBoxPropBrowserPrivate> d_ptr;
    VSN_DECLARE_PRIVATE(GroupBoxPropBrowser);
    VSN_DISABLE_COPY(GroupBoxPropBrowser);
};


#endif /* __VSN_GROUPBOXPROPERTYBROWSER_H */
