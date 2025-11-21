#include <QApplication>
#include <QBoxLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSurfaceFormat>
#include <QCommandLinkButton>

#include <vsn_application.h>
#include "pickingprimitive.h"
#include <last.h>

// ---
static QLineEdit* labelEdit(QVBoxLayout* vGroupLayout, const QString& str, int strMaxWidth)
{
    QHBoxLayout* hGroupLayout = new QHBoxLayout();
    QLabel* labelKey = new QLabel(str);
    QLineEdit* lineEdit = new QLineEdit();
    lineEdit->setReadOnly(true);
    labelKey->setBuddy(lineEdit);
    labelKey->setMinimumWidth(strMaxWidth);
    hGroupLayout->addWidget(labelKey);
    hGroupLayout->addWidget(lineEdit);
    vGroupLayout->addLayout(hGroupLayout);
    return lineEdit;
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

    if (!QtVision::activateLicense())
        return 0;

    app.setApplicationName("Picking Primitive");
    app.setOrganizationName("C3DLabs");
#if 0
    GlobalFlags::SetBuildQuadGrid(true);
    GlobalFlags::SetFaceHighlighter(HighlighterType::ht_Grid);
#endif
    PickingPrimitive* pickingPrimitive = new PickingPrimitive();
    pickingPrimitive->setMinimumSize(QSize(200, 100));
    if (!pickingPrimitive->isValid())
    {
        delete pickingPrimitive;
        return 0;
    }

    QWidget widget;
    QHBoxLayout* hLayout = new QHBoxLayout(&widget);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->setAlignment(Qt::AlignTop);
    hLayout->addWidget(pickingPrimitive, 1);
    hLayout->addLayout(vLayout);

    widget.setWindowTitle(QStringLiteral("Picking Primitive"));

    // Create control widgets
    QCommandLinkButton* info = new QCommandLinkButton();
    info->setText(QStringLiteral("C3D Vision picking primitive"));
    info->setDescription(QString::fromLatin1("This example shows that you can find identification under the mouse cursor."));
    info->setIconSize(QSize(0,0));
    QObject::connect(info, &QPushButton::clicked, pickingPrimitive, &QtVision::QtOpenGLWidget::showCompanyWebSite);

    QGroupBox* groupVis = new QGroupBox(&widget);
    QVBoxLayout* vGroupLayout = new QVBoxLayout(groupVis);
    groupVis->setTitle(QStringLiteral("Vision primitive"));
    QFontMetrics fm(groupVis->font());
    const int strMaxWidth = fm.boundingRect(QStringLiteral("XXXXXXXXXXX")).width();
    QLineEdit* editKey = labelEdit(vGroupLayout, QStringLiteral("Node Key:"), strMaxWidth);
    QLineEdit* editIdx = labelEdit(vGroupLayout, QStringLiteral("Body Idx:"), strMaxWidth);
    QLineEdit* editId  = labelEdit(vGroupLayout, QStringLiteral("Prim Id:"),  strMaxWidth);
    QObject::connect(pickingPrimitive, SIGNAL(setNodeKey(const QString&)), editKey, SLOT(setText(const QString&)));
    QObject::connect(pickingPrimitive, SIGNAL(setBodyIdx(const QString&)), editIdx, SLOT(setText(const QString&)));
    QObject::connect(pickingPrimitive, SIGNAL(setPrimId (const QString&)), editId, SLOT(setText(const QString&)));

    QGroupBox* groupMath = new QGroupBox(&widget);
    QVBoxLayout* mGroupLayout = new QVBoxLayout(groupMath);
    groupMath->setTitle(QStringLiteral("Math primitive"));
    QLineEdit* editPath = labelEdit(mGroupLayout, QStringLiteral("Path hash:"), strMaxWidth);
    QLineEdit* editPrim = labelEdit(mGroupLayout, QStringLiteral("Prim hash:" ), strMaxWidth);
    QObject::connect(pickingPrimitive, SIGNAL(setMathPathIds(const QString&)), editPath, SLOT(setText(const QString&)));
    QObject::connect(pickingPrimitive, SIGNAL(setMathPrimId (const QString&)), editPrim, SLOT(setText(const QString&)));

    QGroupBox* groupType = new QGroupBox(&widget);
    QVBoxLayout* tGroupLayout = new QVBoxLayout(groupType);
    QLineEdit* editType = labelEdit(tGroupLayout, QStringLiteral("Type prim:"), strMaxWidth);
    QObject::connect(pickingPrimitive, SIGNAL(setTypePrim(const QString&)), editType, SLOT(setText(const QString&)));

    vLayout->addWidget(info);
    vLayout->addWidget(groupVis);
    vLayout->addWidget(groupMath);
    vLayout->addWidget(groupType);

    // Show window
    QtVision::setWindowPosition(widget);
    widget.show();
    return app.exec();
}
