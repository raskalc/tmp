#include <action_solid.h>
#include <cur_contour.h>
#include <cur_polyline.h>
#include <mesh.h>
#include <op_swept_parameter.h>
#include <QApplication>
#include <vsn_application.h>
#include <vsn_geometryrep.h>

#include "qt_openglwidget.h"

// Используем пространства имен для удобства
using namespace VSN;
using namespace c3d;

int main(int argc, char** argv)
{


    Application vapp;
    QApplication app(argc, argv);
    app.setApplicationName("Bottle");
    app.setOrganizationName("C3DLabs");

    if (!QtVision::activateLicense())
        return 1;

    QtVision::QtOpenGLSceneWidget glWidget;
    glWidget.mainLight()->SetType(Light::PointLight);
    glWidget.mainLight()->SetDoubleSided(true);
    glWidget.graphicsView()->GetOrientationMarker()->SetVisible(true);
    glWidget.viewport()->SetBackgroundColour(Color(255, 255, 255));

    SceneSegment* pTopSegment = glWidget.sceneContent()->GetRootSegment();
    Q_ASSERT(pTopSegment != nullptr);

    // 1. Определяем точки для профиля бутылки
    std::vector<MbCartPoint> points = {
        // {0.035, 0.00}, {0.036, 0.02}, {0.040, 0.06},
        // {0.045, 0.15}, {0.042, 0.18}, {0.025, 0.20},
        // {0.020, 0.22}, {0.018, 0.235}, {0.022, 0.240}
        {0.0, 0.0}, {0.5,0.5}, {0.0,1.0}
    };
    MbPolyline* polyline = new MbPolyline(points, /*closed=*/true);
    MbCartPoint3D axisPoint(0.0, 0.0, 0.0);
    MbVector3D axisDir(0.0, 1.0, 0.0);
    MbAxis3D axis(axisPoint, axisDir);
    MbContour* contour = new MbContour();
    contour->AddSegment(polyline);
    MbSweptData sweptData(MbPlacement3D(), *contour);
    RevolutionValues params(360.0 * M_PI / 180.0, 0.0, 1);
    MbSNameMaker operNames;
    RPArray<MbSNameMaker> contoursNames;
    MbSolid* resultSolid = nullptr;
    MbResultType result = ::RevolutionSolid(sweptData, axis, params, operNames, contoursNames, resultSolid);

    // 8. Проверка результата и преобразование тела в полигональную сетку (МЕШ)
    if (result == rt_Success && resultSolid != nullptr)
    {
        // 8.1. Задаем параметры триангуляции
        MbStepData stepData;
        stepData.InitStepBySag(0.01);
        stepData.SetAngle(0.5);

        // 8.2. Задаем дополнительные параметры построения меша
        MbFormNote formNote(false, true, true, false, false, true, true);

        // 8.3. Создаем пустой объект MbMesh
        MbMesh* pResultMesh = new MbMesh();

        // 8.4. Выполняем триангуляцию
        resultSolid->CalculateMesh(stepData, formNote, *pResultMesh);

        // 8.5. УДАЛЯЕМ ПРОВЕРКУ МЕША (оставляем ее в блоке)
        {
            // 8.6. Создаем VSN::MeshGeometry и передаем ему MbMesh
            MeshGeometry* mesh = new MeshGeometry();
            mesh->UpdateMesh(pResultMesh);

            // КРИТИЧЕСКОЕ ИСПРАВЛЕНИЕ: Закрываем меш, чтобы VSN начал его обработку
            mesh->CloseMesh();

            // 8.7. Создаем материал и настраиваем его
            Material* pMaterial = new Material();
            Color diffuseColor(100, 150, 255);

            pMaterial->SetDiffuse(diffuseColor);
            pMaterial->SetOpacity(1.0F); // Гарантируем непрозрачность
            pMaterial->SetAmbient(Color(50, 50, 50));

            // 8.8. Создаем узел сцены и добавляем в сцену
            GeometryRep* pRep = new GeometryRep(mesh);

            SceneSegment* pSolidSegment = new SceneSegment(pRep, pTopSegment);

            if (pSolidSegment) {
                // Используем наиболее надежный метод, основанный на заголовке SceneSegment
                pSolidSegment->SetColorPresentationMaterial(diffuseColor);
            }
        }
    }

    // 9. Освобождение памяти - ВОССТАНОВЛЕНИЕ
    delete contour;
    delete resultSolid;

    // 10. Настройка камеры и отображение виджета
    QtVision::createProcessesCameraControls(glWidget.graphicsEngine());
    glWidget.viewport()->ZoomToFit(glWidget.sceneContent()->GetBoundingBox());
    QtVision::setWindowPosition(glWidget);

    glWidget.show();
    return app.exec();
}