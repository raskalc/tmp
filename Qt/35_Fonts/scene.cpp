#include "scene.h"

#include <QFileDialog>
#include <QMessageBox>
#include <vsn_fontregistry.h>
#include <last.h>

//-----------------------------------------------------------------------------
//
// ---
Properties::Properties(FontsScene* pSceneWidget, QObject* parent)
    : QObject(parent)
    , m_pSceneWidget(pSceneWidget)
{
}

//-----------------------------------------------------------------------------
//
// ---
Properties::~Properties()
{
}

//-----------------------------------------------------------------------------
//
// ---
void Properties::initControls()
{
    m_buttonInfo = new QCommandLinkButton;
    m_buttonInfo->setText(QObject::tr("C3D Vision fonts"));
    m_buttonInfo->setDescription(QObject::tr("This example shows how you can use fonts."));
    m_buttonInfo->setIconSize(QSize(0, 0));
    QObject::connect(m_buttonInfo, &QPushButton::clicked, m_pSceneWidget, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    // Fill in the list of font familes
    m_fontsComboBox = new QComboBox;
    const std::set<std::wstring> fontFamilies = VSN::FontRegistry::Instance().GetFamilies();
    for (const auto& family : fontFamilies)
        m_fontsComboBox->addItem(QString::fromWCharArray(family.c_str()));

    // Choose default font
    m_fontsComboBox->setCurrentText(QString::fromWCharArray(Font::Default().GetFamilyName().c_str()));

    const int sizes[] = { 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 36, 48, 54, 72, 88, 96, 120, 150, 170, 200, 250, 300, 350 };
    m_sizesComboBox = new QComboBox;
    for (int i : sizes)
        m_sizesComboBox->addItem(std::to_string(i).c_str());

    m_sizesComboBox->setCurrentText("72");

    // Choose default font styles
    m_checkBold = new QCheckBox;
    m_checkBold->setText(QObject::tr("Bold"));
    m_checkBold->setChecked(Font::Default().IsBold());

    m_checkItalic = new QCheckBox;
    m_checkItalic->setText(QObject::tr("Italic"));
    m_checkItalic->setChecked(Font::Default().IsItalic());

    m_buttonRegFont = new QPushButton;
    m_buttonRegFont->setText(QObject::tr("Register font"));

    m_layout = new QVBoxLayout;
    m_layout->addWidget(m_buttonInfo);
    m_layout->addWidget(m_fontsComboBox);
    m_layout->addWidget(m_sizesComboBox);
    m_layout->addWidget(m_checkBold);
    m_layout->addWidget(m_checkItalic);
    m_layout->addWidget(m_buttonRegFont);

    validateStyleCheckBoxes();

    connect(m_fontsComboBox, SIGNAL(currentIndexChanged(int)), SLOT(fontsComboBoxChanged()));
    connect(m_sizesComboBox, SIGNAL(currentIndexChanged(int)), SLOT(updateCurrentFont()));
    connect(m_checkBold, SIGNAL(toggled(bool)), SLOT(updateCurrentFont()));
    connect(m_checkItalic, SIGNAL(toggled(bool)), SLOT(updateCurrentFont()));
    connect(m_buttonRegFont, SIGNAL(clicked()), SLOT(registerFont()));

    updateCurrentFont();
}

//-----------------------------------------------------------------------------
//
// ---
QLayout* Properties::getLayout()
{
    return m_layout;
}

//-----------------------------------------------------------------------------
//
// ---
void Properties::fontsComboBoxChanged()
{
    validateStyleCheckBoxes();
    updateCurrentFont();
}

//-----------------------------------------------------------------------------
//
// ---
void Properties::updateCurrentFont()
{
    const std::wstring family = m_fontsComboBox->currentText().toStdWString();
    const size_t size = std::stoi(m_sizesComboBox->currentText().toStdString());
    const bool bold = m_checkBold->isChecked();
    const bool italic = m_checkItalic->isChecked();

    std::unique_ptr<Font> font(new Font(family, static_cast<uint>(size), bold, italic));

    if (font->IsValid())
        emit fontChanged(*font);
    else
        emit fontChanged(Font::Default());
}

//-----------------------------------------------------------------------------
//
// ---
void Properties::registerFont()
{
    // Register new font from file
    bool bold;
    bool italic;
    auto fileName = QFileDialog::getOpenFileName(nullptr, tr("Open Font"), "", tr("Any Files (*.*)"));
    const std::wstring regFontName = FontRegistry::Instance().RegisterFont(fileName.toStdWString(), bold, italic).c_str();

    if (regFontName != L"")
    {
        if (m_fontsComboBox->findText(QString::fromWCharArray(regFontName.c_str())) == -1)
            m_fontsComboBox->addItem(QString::fromWCharArray(regFontName.c_str()));

        updateFontsComboBox(regFontName);
        m_checkBold->setChecked(bold);
        m_checkItalic->setChecked(italic);

        QMessageBox msgBox;
        msgBox.setText(QString("Font registered: ") + QString::fromWCharArray(regFontName.c_str()));
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setIcon(QMessageBox::Information);
        msgBox.exec();
    }
    else
        if (fileName != "")
        {
            QMessageBox msgBox;
            msgBox.setText(QString("The font was not registered"));
            msgBox.setStandardButtons(QMessageBox::Ok);
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.exec();
        }
}

//-----------------------------------------------------------------------------
//
// ---
void Properties::validateStyleCheckBoxes()
{
    const std::wstring family = m_fontsComboBox->currentText().toStdWString();

    bool boldValid = Font(family, 10, true, false).IsValid();
    bool italicValid = Font(family, 10, false, true).IsValid();
    bool boldItalicValid = Font(family, 10, true, true).IsValid();

    m_checkBold->setEnabled(boldValid || boldItalicValid);
    if (!m_checkBold->isEnabled())
        m_checkBold->setChecked(false);

    m_checkItalic->setEnabled(italicValid || boldItalicValid);
    if (!m_checkItalic->isEnabled())
        m_checkItalic->setChecked(false);
}

//-----------------------------------------------------------------------------
//
// ---
void Properties::updateFontsComboBox(const std::wstring& fontToSelect)
{
    VSN_ASSERT(m_fontsComboBox != nullptr);

    // Fill in the list of font familes
    m_fontsComboBox->clear();
    const std::set<std::wstring> fontFamilies = FontRegistry::Instance().GetFamilies();
    for (const auto& family : fontFamilies)
        m_fontsComboBox->addItem(QString::fromWCharArray(family.c_str()));

    m_fontsComboBox->setCurrentText(QString::fromWCharArray(fontToSelect.c_str()));
}

//-----------------------------------------------------------------------------
//
// ---
FontsScene::FontsScene()
{
    mainLight()->SetDoubleSided(true);
    viewport()->SetBackgroundColour(Color(210, 210, 210));

    QtVision::createProcessesCameraControls(graphicsEngine());
}

//-----------------------------------------------------------------------------
//
// ---
FontsScene::~FontsScene()
{
}

//-----------------------------------------------------------------------------
//
// ---
LabelGeometry* FontsScene::createTextGeometry(const WString& text)
{
    SceneSegment* pTopSegment = sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    m_pTextGeometry = GeometryFactory::Instance()->CreateText(text);
    new SceneSegment(new GeometryRep(m_pTextGeometry), pTopSegment);

    viewport()->ZoomToFit(sceneContent()->GetBoundingBox());

    return m_pTextGeometry;
}

//-----------------------------------------------------------------------------
//
// ---
LabelGeometry* FontsScene::getTextGeometry()
{
    return m_pTextGeometry;
}

//-----------------------------------------------------------------------------
//
// ---
void FontsScene::setFont(const Font& font)
{
    if (font.IsValid())
    {
        m_pTextGeometry->SetFont(font);
        update();
    }
}
