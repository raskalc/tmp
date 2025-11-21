#include "resource.h"
#include <QObject>

#include <last.h>

namespace Res {

const QString strFilters   = QObject::tr("Files *.c3d *.sat *.obj *.step *.stp *.x_b *.jt *.JT");
const QString strFileC3D   = QObject::tr("File C3D (*.c3d)");
const QString strFileOBJ   = QObject::tr("File OBJ (*.obj)");
const QString strFileACISC = QObject::tr("File ACISC (*.sat)");
const QString strFileSTEP  = QObject::tr("File STEP (*.step)");
const QString strFileStp   = QObject::tr("File STEP (*.stp)");
const QString strFilePARASOLID = QObject::tr("File PARASOLID (*.x_b)");
const QString strFileJT    = QObject::tr("File JT (*.jt *.JT)");

QStringList openSaveFilters()
{
    QStringList filters;
    filters.append(Res::strFilters);
    filters.append(Res::strFileC3D);
    filters.append(Res::strFileOBJ);
    filters.append(Res::strFileACISC);
    filters.append(Res::strFileSTEP);
    filters.append(Res::strFileStp);
    filters.append(Res::strFilePARASOLID);
    filters.append(Res::strFileJT);
    return filters;
}

//----------------------------------------------------------------------------
// 
// ---
QIcon createIcon(ImagesId id, bool onlyLarge)
{
    QIcon icon;
    switch (id)
    {
        case Image_New:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(":/res/new16x16.png"));
            icon.addPixmap(QPixmap(":/res/new32x32.png"));
            break;
        case Image_Open:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(QStringLiteral(":/res/open16x16.png")));
            icon.addPixmap(QPixmap(QStringLiteral(":/res/open32x32.png")));
            break;
        case Image_Save:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(QStringLiteral(":/res/save16x16.png")));
            icon.addPixmap(QPixmap(QStringLiteral(":/res/save32x32.png")));
            break;
        case Image_SaveAs:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(QStringLiteral(":/res/saveasfile16x16.png")));
            icon.addPixmap(QPixmap(QStringLiteral(":/res/saveasfile32x32.png")));
            break;
        case Image_Clipboard:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(QStringLiteral(":/res/clipboard16x16.png")));
            icon.addPixmap(QPixmap(QStringLiteral(":/res/clipboard32x32.png")));
            break;
        case Image_Close:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(QStringLiteral(":/res/close16x16.png")));
            icon.addPixmap(QPixmap(QStringLiteral(":/res/close32x32.png")));
            break;
        case Image_Cut:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/cut16x16.png")));
            break;
        case Image_Undo:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/undo16x16.png")));
            break;
        case Image_Redo:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/redo16x16.png")));
            break;
        case Image_Print:
            if (!onlyLarge)
                icon.addPixmap(QPixmap(QStringLiteral(":/res/print16x16.png")));
            icon.addPixmap(QPixmap(QStringLiteral(":/res/print32x32.png")));
            break;
        case Image_ViewShadedWireframe:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_shadedwireframe32x32.png")));
            break;
        case Image_ViewShaded:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_shaded32x32.png")));
            break;
        case Image_ViewWireframe:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_wireframe32x32.png")));
            break;
        case Image_ViewWirefrmquad:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_wirefrmquad32x32.png")));
            break;
        case Image_ViewHiddenremoved:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_hiddenremoved32x32.png")));
            break;
        case Image_ViewFront:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_front_32x32.png")));
            break;
        case Image_ViewBack:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_back_32x32.png")));
            break;
        case Image_ViewTop:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_top_32x32.png")));
            break;
        case Image_ViewBottom:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_bottom_32x32.png")));
            break;
        case Image_ViewLeft:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_left_32x32.png")));
            break;
        case Image_ViewRight:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_right_32x32.png")));
            break;
        case Image_ViewIsometry_x:
            icon.addPixmap(QPixmap(QStringLiteral(":/res/view_isometry_x_32x32.png")));
            break;
        default:
            Q_ASSERT(false);
            break;
    }
    return icon;
}

//----------------------------------------------------------------------------
// 
// ---
QIcon createIcon(const QString& smallIcon, const QString& largeIcon)
{
    QIcon icon;
    if (!smallIcon.isEmpty())
        icon.addPixmap(QPixmap(smallIcon));
    if (!largeIcon.isEmpty())
        icon.addPixmap(QPixmap(largeIcon));
    return icon;
}

};