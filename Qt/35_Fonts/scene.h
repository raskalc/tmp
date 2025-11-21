#ifndef __SCENE_H
#define __SCENE_H

#include <QVBoxLayout>
#include <QCommandLinkButton>
#include <QComboBox>
#include <QCheckBox>
#include <qt_openglwidget.h>

#include <vsn_font.h>

using namespace VSN;
class FontsScene;
/* Properties */
class Properties : public QObject
{
    Q_OBJECT
public:
    Properties(FontsScene* pSceneWidget, QObject* parent);
    virtual ~Properties();
public:
    void initControls();
    QLayout* getLayout();
private:
Q_SIGNALS:
    void fontChanged(const Font& font);
private Q_SLOTS:
    void fontsComboBoxChanged();
    void updateCurrentFont();
    void registerFont();
private:
    void validateStyleCheckBoxes();
    void updateFontsComboBox(const std::wstring& fontToSelect);
private:
    QCommandLinkButton* m_buttonInfo;
    QComboBox* m_fontsComboBox;
    QComboBox* m_sizesComboBox;
    QCheckBox* m_checkBold;
    QCheckBox* m_checkItalic;
    QPushButton* m_buttonRegFont;
    QVBoxLayout* m_layout;
    FontsScene* m_pSceneWidget;
};

/* Scene */
class FontsScene : public QtVision::QtOpenGLSceneWidget
{
    Q_OBJECT
public:
    FontsScene();
    virtual ~FontsScene();
public:
    LabelGeometry* createTextGeometry(const WString& text);
    LabelGeometry* getTextGeometry();
public Q_SLOTS:
    void setFont(const Font& font);
private:
    LabelGeometry* m_pTextGeometry = nullptr;
};

#endif /* __SCENE_H */
