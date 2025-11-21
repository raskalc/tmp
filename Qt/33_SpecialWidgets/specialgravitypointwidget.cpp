#include "specialgravitypointwidget.h"
#include <QColorDialog>
#include <qt_colorbutton.h>
#include <last.h>

/* SpecialWidgets */
SpecialGravityPointWidget::SpecialGravityPointWidget()
{
    m_pWidget = new GravityPointWidget(graphicsScene());
    QtVision::createProcessesCameraControls(graphicsEngine());
    m_pWidget->SetSize(15);
}

//-----------------------------------------------------------------------------
//
// ---
SpecialGravityPointWidget::~SpecialGravityPointWidget()
{
    VSN_DELETE_AND_NULL(m_pWidget);
}


//-----------------------------------------------------------------------------
//
// ---
void SpecialGravityPointWidget::initializeGL()
{
    QtOpenGLSceneWidget::initializeGL();
    viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    viewport()->GetCamera()->SetUpVector(MbVector3D(0.0, 1.0, 0.0));
    viewport()->GetCamera()->SetViewOrientation(Orientation::Front);
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialGravityPointWidget::ChangePrimaryColor(const QColor& color)
{
    m_pWidget->SetPrimaryColor(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialGravityPointWidget::ChangeColorSphere(const QColor& color)
{
    m_pWidget->SetSphereColor(Color(color.red(), color.green(), color.blue()));
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialGravityPointWidget::UpdateType(int Index)
{
    m_pWidget->SetStyle((GravityPointWidget::Style)(Index));
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialGravityPointWidget::ChangedSize(int nValue)
{
    m_pWidget->SetSize(nValue);
    update();
}

//-----------------------------------------------------------------------------
//
// ---
void SpecialGravityPointWidget::ChangedWidth(int nValue)
{
    m_pWidget->SetWidth(nValue);
    update();
}
