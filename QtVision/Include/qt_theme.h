///////////////////////////////////////////////////////////////////////////////
/**
  \file
  \brief \ru .
         \en .\~
*/
///////////////////////////////////////////////////////////////////////////////
#ifndef __QT_THEME_H
#define __QT_THEME_H

#include <QBrush>
#include <QObject>
#include <qt_global.h>

class QMenu;
class QPalette;
class QSettings;

namespace VSN {
/** \brief \ru ВНИМАНИЕ! Этот файл не является частью API Vision. Он необходим для иллюстрации использования
               ядра Vision с библиотекой Qt и ее классами. Этот заголовочный файл может изменяться от версии
               к версии без предупреждения или полностью удаляться.
           \en WARNING! The file is not a part of API Vision. It is needed to illustrate how to use the Vision kernel
               with Qt library and its classes. This header file can be changed from a version to a version with
               no warning or completely deleted.\~
*/
namespace QtVision {

class ThemePrivate;
/* Theme */
class QT_CLASS Theme : public QObject
{
    Q_OBJECT
public:
    Theme(const QString& id, QObject* parent = nullptr);
    ~Theme() override;
public:
    enum Color
    {
        BackgroundColorDisabled,
        ComboBoxTextColor,
        DockWidgetResizeHandleColor,
        FancyToolBarSeparatorColor,
        FancyToolButtonHoverColor,
        FancyToolButtonSelectedColor,
        MenuBarItemTextColorDisabled,
        MenuBarItemTextColorNormal,
        MenuItemTextColorDisabled,
        MenuItemTextColorNormal,
        PanelStatusBarBackgroundColor,
        PanelTextColorDark,
        PanelTextColorLight,
        ProgressBarTitleColor,
        /* Palette for QPalette */
        PaletteWindow,
        PaletteWindowText,
        PaletteBase,
        PaletteAlternateBase,
        PaletteToolTipBase,
        PaletteToolTipText,
        PaletteText,
        PaletteButton,
        PaletteButtonText,
        PaletteBrightText,
        PaletteHighlight,
        PaletteHighlightedText,
        PaletteLink,
        PaletteLinkVisited,

        PaletteLight,
        PaletteMidlight,
        PaletteDark,
        PaletteMid,
        PaletteShadow,

        PaletteWindowDisabled,
        PaletteWindowTextDisabled,
        PaletteBaseDisabled,
        PaletteAlternateBaseDisabled,
        PaletteToolTipBaseDisabled,
        PaletteToolTipTextDisabled,
        PaletteTextDisabled,
        PaletteButtonDisabled,
        PaletteButtonTextDisabled,
        PaletteBrightTextDisabled,
        PaletteHighlightDisabled,
        PaletteHighlightedTextDisabled,
        PaletteLinkDisabled,
        PaletteLinkVisitedDisabled,

        PaletteLightDisabled,
        PaletteMidlightDisabled,
        PaletteDarkDisabled,
        PaletteMidDisabled,
        PaletteShadowDisabled,

        PalettePlaceholderText,
        PalettePlaceholderTextDisabled,

        /* Icons */
        IconsBaseColor,
        IconsDisabledColor,
        IconsInfoToolBarColor,
        IconsWarningColor,
        IconsWarningToolBarColor,
    };

    enum ImageFile {
    };

    enum Flag {
        DrawTargetSelectorBottom,
        DrawSearchResultWidgetFrame,
        DrawIndicatorBranch,
        DrawToolBarHighlights,
        DrawToolBarBorders,
        ComboBoxDrawTextShadow,
        DerivePaletteFromTheme,
        ApplyThemePaletteGlobally,
        FlatToolBars,
        FlatSideBarIcons,
        FlatProjectsMode,
        FlatMenuBar,
        ToolBarIconShadow,
        WindowColorAsBase,
        DarkUserInterface
    };

    Q_ENUM(Color)
    Q_ENUM(ImageFile)
    Q_ENUM(Flag)

    Q_INVOKABLE bool flag(Theme::Flag f) const;
    Q_INVOKABLE QColor color(Theme::Color role) const;
    QString imageFile(ImageFile imageFile, const QString &fallBack) const;
    QPalette palette() const;
    QStringList preferredStyles() const;
    QString defaultTextEditorColorScheme() const;

    QString id() const;
    QString filePath() const;
    QString displayName() const;
    void setDisplayName(const QString& displayName);

    void readSettings(QSettings& settings);

    static bool systemUsesDarkMode();
    static QPalette initialPalette();

    static void setInitialPalette(Theme *initTheme);

    static void setHelpMenu(QMenu* menu);
protected:
    Theme(Theme* originTheme, QObject* parent = nullptr);
    ThemePrivate* d;
private:
    friend QT_FUNC(Theme*) visionTheme();
    friend QT_FUNC(Theme*) proxyTheme();
    QPair<QColor, QString> readNamedColor(const QString& color) const;
};

QT_FUNC(Theme*) visionTheme();
QT_FUNC(Theme*) proxyTheme();
QT_FUNC(void) setVisionTheme(Theme* theme);

} // namespace QtVision

} // namespace VSN


#endif /* __QT_THEME_H */
