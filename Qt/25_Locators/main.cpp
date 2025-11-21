#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QAction>
#include <QToolButton>
#include <QLabel>
#include <QLineEdit>
#include <QTableWidget>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QCommandLinkButton>

#include <vsn_application.h>
#include "locators.h"
#include <last.h>

static QString strNodeKey = QStringLiteral("Node Key");
static QString strBodyIdx = QStringLiteral("Body Idx");
static QString strPrimId  = QStringLiteral("Prim Id");

static QString strPath = QStringLiteral("Path hash");
static QString strPrim = QStringLiteral("Prim hash");

static QWidget* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, bool doubleEdit, bool readOnly, int strMaxWidth)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
    QWidget* lineEdit = nullptr;
    if (doubleEdit)
        lineEdit = new QDoubleSpinBox();
    else
    {
        lineEdit = new QLineEdit();
        ((QLineEdit*)lineEdit)->setReadOnly(readOnly);
    }
    labelKey->setBuddy(lineEdit);
    if (strMaxWidth != -1)
        labelKey->setMinimumWidth(strMaxWidth);
    hGroupLayout->addWidget(labelKey);
    hGroupLayout->addWidget(lineEdit);
    if (vGroupLayout)
        vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
}


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Locators");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    Locators* pLocators = new Locators();
    pLocators->setMinimumSize(QSize(200, 100));
    if (!pLocators->isValid())
    {
        delete pLocators;
        return 0;
    }

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pLocators, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Locators"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision locators"));
//    info->setDescription(QString::fromLatin1("This example shows that you can find identification under the mouse cursor."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, pLocators, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupFilter = new QGroupBox(&widget);
    groupFilter->setTitle(QStringLiteral("Type Locator"));
    QHBoxLayout* fGroupLayout = new QHBoxLayout(groupFilter);
    fGroupLayout->setContentsMargins(6, 6, 6, 6); // setMargin(0); 
    fGroupLayout->setSpacing(0);

    QComboBox* typeSwitcherBox = new QComboBox(groupFilter);
    typeSwitcherBox->addItem("Model",   QVariant(LocatorsProcess::Model));
    typeSwitcherBox->addItem("Plane",   QVariant(LocatorsProcess::Plane));
    typeSwitcherBox->addItem("Surface", QVariant(LocatorsProcess::Surface));
    QObject::connect(typeSwitcherBox, SIGNAL(activated(int)), pLocators, SLOT(slotLocatorChenged(int)));
    fGroupLayout->addWidget(typeSwitcherBox);

    QGroupBox* groupLocCoords = new QGroupBox(&widget);
    groupLocCoords->setTitle(QStringLiteral("Locator coordinates"));
    QVBoxLayout* locLayout = new QVBoxLayout(groupLocCoords);
    locLayout->setContentsMargins(6, 6, 6, 6);
    locLayout->setSpacing(4);
    QLineEdit* xEdit = (QLineEdit*)labelEdit(locLayout, QString("Axis X"), false, true, -1);
    QObject::connect(pLocators, SIGNAL(valueLocXChanged(const QString &)), xEdit, SLOT(setText(const QString &)));
    QLineEdit* yEdit = (QLineEdit*)labelEdit(locLayout, QString("Axis Y"), false, true, -1);
    QObject::connect(pLocators, SIGNAL(valueLocYChanged(const QString &)), yEdit, SLOT(setText(const QString &)));

    QGroupBox* groupConvertCoords = new QGroupBox(&widget);
    groupLocCoords->setTitle(QStringLiteral("Convert coordinates"));
    QVBoxLayout* convertLayout = new QVBoxLayout(groupConvertCoords);
    convertLayout->setContentsMargins(6, 6, 6, 6);
    convertLayout->setSpacing(4);
    QLineEdit* xConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Axis X"), false, true, -1);
    QObject::connect(pLocators, SIGNAL(valueConvertXChanged(const QString &)), xConvertEdit, SLOT(setText(const QString &)));
    QLineEdit* yConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Axis Y"), false, true, -1);
    QObject::connect(pLocators, SIGNAL(valueConvertYChanged(const QString &)), yConvertEdit, SLOT(setText(const QString &)));
    QLineEdit* zConvertEdit = (QLineEdit*)labelEdit(convertLayout, QString("Axis Z"), false, true, -1);
    QObject::connect(pLocators, SIGNAL(valueConvertZChanged(const QString &)), zConvertEdit, SLOT(setText(const QString &)));

    vLayout->addWidget(info);
    vLayout->addWidget(groupFilter);
    vLayout->addWidget(groupLocCoords);
    vLayout->addWidget(groupConvertCoords);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();;
}
