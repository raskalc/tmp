#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QAction>
#include <QToolButton>
#include <QLabel>
#include <QLineEdit>
#include <QFormLayout>
#include <QMainWindow>
#include <QDockWidget>
#include <QTableWidget>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QCommandLinkButton>

#include <vsn_application.h>
#include "selection.h"
#include <last.h>

static QSize sizeIcons = QSize(28, 28);

static QString strNodeKey = QStringLiteral("Node Key");
static QString strBodyIdx = QStringLiteral("Body Idx");
static QString strPrimId  = QStringLiteral("Prim Id");

static QString strPath = QStringLiteral("Path hash");
static QString strPrim = QStringLiteral("Prim hash");

static QAction* createButton(const QString& fileName, QGroupBox* groupFilter, QHBoxLayout* fGroupLayout)
{
    QToolButton* filterBut = new QToolButton(groupFilter);
    filterBut->setIconSize(QSize(24, 24));
    filterBut->setIconSize(sizeIcons);
    QAction* actFilter = new QAction(QIcon(fileName), "", groupFilter);
    actFilter->setObjectName(QString("ID_") + fileName);
    actFilter->setCheckable(true);
    filterBut->setDefaultAction(actFilter);
    fGroupLayout->addWidget(filterBut);
    return actFilter;
}

QToolButton* createToolButton(const QIcon& icon, QLayout* layout, bool checkable = true, const char* nameProp = nullptr, int value = 0)
{
    QToolButton* button = new QToolButton();
    button->setCheckable(checkable);
    button->setIconSize(sizeIcons);
    button->setIcon(icon);
    if (nameProp)
        button->setProperty(nameProp, QVariant(value));
    layout->addWidget(button);
    return button;
}

// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Selection");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    Selection* pSelection = new Selection();
    pSelection->setMinimumSize(QSize(200, 100));
    pSelection->headToolbar();

    QMainWindow mainWindow;
    mainWindow.setWindowTitle(QStringLiteral("Selection"));

    QDockWidget* pDockGeometryList = new QDockWidget(QObject::tr("Scene segments"));
    pDockGeometryList->setFeatures(QDockWidget::NoDockWidgetFeatures);
    QWidget* pGeometryList = pSelection->createGeometryList(pDockGeometryList);
    pDockGeometryList->setWidget(pGeometryList);
    mainWindow.addDockWidget(Qt::LeftDockWidgetArea, pDockGeometryList);

    QWidget& widget = *new QWidget();
    mainWindow.setCentralWidget(&widget);

    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pSelection, 1);
    hLayout->addLayout(vLayout);
#if 0
    GlobalFlags::SetBuildQuadGrid(true);
    GlobalFlags::SetFaceHighlighter(HighlighterType::ht_Grid);
#endif
    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision selection"));
    info->setDescription(QString::fromLatin1("This example shows that you can find identification under the mouse cursor."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, pSelection, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupFilter = new QGroupBox(&widget);
    groupFilter->setTitle(QStringLiteral("Filter"));
    QHBoxLayout* fGroupLayout = new QHBoxLayout(groupFilter);
    fGroupLayout->setContentsMargins(0, 0, 0, 0);
    fGroupLayout->setSpacing(0);

    QActionGroup* actionGroupFilter = new QActionGroup(pSelection);
    actionGroupFilter->setExclusive(false);

    actionGroupFilter->addAction(createButton(":/res/filterbody24x24.png", groupFilter, fGroupLayout))->setToolTip("Body");
    actionGroupFilter->addAction(createButton(":/res/filterface24x24.png", groupFilter, fGroupLayout))->setToolTip("Face");
    actionGroupFilter->addAction(createButton(":/res/filteredge24x24.png", groupFilter, fGroupLayout))->setToolTip("Edge");
    actionGroupFilter->addAction(createButton(":/res/filtervertex24x24.png", groupFilter, fGroupLayout))->setToolTip("Vertex");

    pSelection->setGroupFilter(actionGroupFilter);
    QObject::connect(actionGroupFilter, SIGNAL(triggered(QAction*)), pSelection, SLOT(slotFilterTriggered(QAction*)));

    QGroupBox* groupColors = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayoutColors = new QVBoxLayout(groupColors);
    groupColors->setTitle(QStringLiteral("Options"));
    QCheckBox* highlightBox = new QCheckBox(QObject::tr("dynamic highlighting"));
    highlightBox->setChecked(true);
    QObject::connect(highlightBox, SIGNAL(stateChanged(int)), pSelection, SLOT(slotDynamicHighlighting(int)));

    ColorButton* highlightColor = new ColorButton(groupColors);
    highlightColor->setText(QObject::tr("Highlight"));
    highlightColor->setColor(pSelection->highlightColor());
    QObject::connect(highlightColor, SIGNAL(colorChanged(const QColor&)), pSelection, SLOT(slotHighlightColor(const QColor&)));
    ColorButton* selectionColor = new ColorButton(groupColors);
    selectionColor->setText(QObject::tr("Selection"));
    selectionColor->setColor(pSelection->selectionColor());
    QObject::connect(selectionColor, SIGNAL(colorChanged(const QColor&)), pSelection, SLOT(slotSelectionColor(const QColor&)));
    vGroupLayoutColors->addWidget(highlightBox);
    vGroupLayoutColors->addWidget(highlightColor);
    vGroupLayoutColors->addWidget(selectionColor);
#if OTHER_METHOD_2
    QToolButton* selectionArea = new QToolButton(widget);
    selectionArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    selectionArea->setText(QString("Select By Rect"));
    QObject::connect(selectionArea, SIGNAL(pressed()), pSelection, SLOT(slotSelectByRectTriggered()));
#endif
    QGroupBox* groupVis = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayout = new QVBoxLayout(groupVis);
    groupVis->setTitle(QStringLiteral("Vision primitive"));

    QFontMetrics fm(groupVis->font());
//    const int strMaxWidth = fm.boundingRect(QStringLiteral("XXXXXXXXXXX")).width();

    QTableWidget* tableWidget = new QTableWidget(groupVis);
    tableWidget->setColumnCount(3);
    tableWidget->setRowCount(0);
    vGroupLayout->addWidget(tableWidget);
    pSelection->setVisionTable(tableWidget);
    tableWidget->setHorizontalHeaderItem(0, new QTableWidgetItem(strNodeKey));
    tableWidget->setColumnWidth(0, fm.boundingRect(strNodeKey).width() + fm.height() * 2 );
    tableWidget->setHorizontalHeaderItem(1, new QTableWidgetItem(strBodyIdx));
    tableWidget->setColumnWidth(1, fm.boundingRect(strBodyIdx).width() + fm.height() * 2);
    tableWidget->setHorizontalHeaderItem(2, new QTableWidgetItem(strPrimId));
    tableWidget->setColumnWidth(2, fm.boundingRect(strPrimId).width() + fm.height() * 2);

    QGroupBox* groupMath = new QGroupBox(&widget);
    QVBoxLayout* mGroupLayout = new QVBoxLayout(groupMath);
    groupMath->setTitle(QStringLiteral("Math primitive"));

    QTableWidget* mathTableWidget = new QTableWidget(groupVis);
    mathTableWidget->setColumnCount(2);
    mathTableWidget->setRowCount(0);
    pSelection->setMathTable(mathTableWidget);
    mGroupLayout->addWidget(mathTableWidget);
    mathTableWidget->setHorizontalHeaderItem(0, new QTableWidgetItem(strPath));
    mathTableWidget->setColumnWidth(0, fm.boundingRect(strPath).width() + fm.height() * 2);
    mathTableWidget->setHorizontalHeaderItem(1, new QTableWidgetItem(strPrim));
    mathTableWidget->setColumnWidth(1, fm.boundingRect(strPrim).width() + fm.height() * 2);

    vLayout->addWidget(info);

#if OTHER_METHOD_2
    vLayout->addWidget(selectionArea);
#endif
    vLayout->addWidget(groupFilter);
    vLayout->addWidget(groupColors);
    vLayout->addWidget(groupVis);
    vLayout->addWidget(groupMath);

    // Show window
    QtVision::setWindowPosition(mainWindow);
    mainWindow.show();
    pSelection->setFocus();

    return app.exec();
}
