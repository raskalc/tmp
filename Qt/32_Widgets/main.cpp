#include <QApplication>
#include <QSurfaceFormat>

#include <vsn_application.h>
#include <qt_openglwidget.h>
#include "qexampletools.h"
#include <qfontdatabase.h>

#include <qbuttongroup.h>

#include <vsn_mathsketchgeometry.h>
#include <vsn_gridgeometry.h>

#include "extrudeeditor.h"
#include "nurbseditor.h"
#include "objectseditor.h"
#include "view.h"

#include "utils.h"
#include "vsn_widgets.h"

#include <last.h>


//-----------------------------------------------------------------------------
//  toolbars to edit object
// ---
void ObjectEditPage(ExampleWidget & w, VSN::ObjectsEditor & editor )
{
    QIcon rotate_icon(":/res/rotate.png");
    QIcon move_icon(":/res/move.png");

    QButtonGroup * group = new QButtonGroup(&w);
    auto transform = w.toolButtons("Transform mode", { &move_icon, &rotate_icon });

    for (auto button : transform)
    {
        button->setCheckable(true);
        group->addButton(button);
    }

    QObject::connect(transform[0], &QToolButton::released, std::bind(&ObjectsEditor::SetTransfromMode, &editor, TransformModes::Move));
    QObject::connect(transform[1], &QToolButton::released, std::bind(&ObjectsEditor::SetTransfromMode, &editor, TransformModes::Rotate));
    transform[static_cast<uint>(editor.GetTransformMode())]->setChecked(true);

    QIcon box_icon(":/res/cube.png");
    QIcon cylinder_icon(":/res/cylinder.png");

    auto new_objects = w.toolButtons("Add geometry", { &box_icon, &cylinder_icon });

    QObject::connect(new_objects[0], &QToolButton::released, std::bind(&ObjectsEditor::AddCube, &editor));
    QObject::connect(new_objects[1], &QToolButton::released, std::bind(&ObjectsEditor::AddCylinder, &editor));
};


// ---
int main(int argc, char** argv)
{
#if defined(WIN32) /*&& defined(HUNT_FOR_MEM_LEAKS)*/
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    Math::SetMultithreadedMode(mtm_Off);

    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Widgets example");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 0;

    auto view = new SceneView();
    VSN::ExtrudeEditor extrusion(view->graphicsScene());
    VSN::NurbsEditor   nurbs(view->graphicsScene());
    VSN::ObjectsEditor objects(view->graphicsScene(), view->graphicsEngine()->GetObjectPickSelection());
    extrusion.Hide();
    objects.Hide();

    /// set material to extrusion geometry
    RenderLayerSettings settings;
    settings.m_pMaterial.reset(new Material(Color(227, 66, 52)));
    settings.m_pMaterial->SetOpacity(0.65f);
    view->graphicsView()->GetGraphicsScene()->SetRenderLayerSettings(1, settings);
    view->camera()->SetViewOrientation(Orientation::IsoXYZ);
    view->ZoomToFit();

    // Init Gui
    ExampleWidget example("C3D Vision", view);

    QObject::connect(example.comboBox("Orientation widget:", {"Triad","Box"}), (void (QComboBox::*)(int))&QComboBox::activated, [&](int index)
    {
        view->setOrientationWidget(index == 0 ? OrientationWidget::Triad : OrientationWidget::Box);
        view->update();
    });

    QStringList list;
    list.append("Nurbs editor");
    list.append("Extrusion editor");
    list.append("Geometry editor");

    QGroupBox * active_page = nullptr;
    QObject::connect(example.comboBox("Example of editor:", list), (void (QComboBox::*)(int))&QComboBox::activated, [&](int index)
    {
        delete active_page;
        active_page = nullptr;

        switch (index)
        {
            case 0:
                extrusion.Hide();
                objects.Hide();
                nurbs.Show();
                break;
            case 1:
                extrusion.Show();
                nurbs.Hide();
                objects.Hide();
                break;
            case 2:
                extrusion.Hide();
                nurbs.Hide();
                objects.Show();
                active_page = example.group("", [&objects](ExampleWidget * w) { ObjectEditPage(*w, objects); });         
                break;
        }

        view->ZoomToFit();
        view->update();
    });
    
    QtVision::setWindowPosition(example);
    example.show();
    return app.exec();
}
