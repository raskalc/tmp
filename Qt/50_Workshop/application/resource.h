#ifndef __VSN_RESOURCE_H
#define __VSN_RESOURCE_H

#include <QIcon>

namespace Res {

extern const QString strFilters;
extern const QString strFileC3D;
extern const QString strFileOBJ;
extern const QString strFileACISC;
extern const QString strFileSTEP;
extern const QString strFileStp;
extern const QString strFilePARASOLID;
extern const QString strFileJT;

QStringList openSaveFilters();

enum ImagesId
{
    Image_New,
    Image_Open,
    Image_Save,
    Image_SaveAs,
    Image_Clipboard,
    Image_Close,
    Image_Cut,
    Image_Undo,
    Image_Redo,
    Image_Print,

    Image_ViewShadedWireframe,
    Image_ViewShaded,
    Image_ViewWireframe,
    Image_ViewWirefrmquad,
    Image_ViewHiddenremoved,

    Image_ViewFront,
    Image_ViewBack,
    Image_ViewTop,
    Image_ViewBottom,
    Image_ViewLeft,
    Image_ViewRight,
    Image_ViewIsometry_x,
};

QIcon createIcon(ImagesId id, bool onlyLarge = false);
QIcon createIcon(const QString& smallIcon, const QString& largeIcon);


};

#endif // __VSN_RESOURCE_H
