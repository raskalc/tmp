#include <action_solid.h>
#include <cur_polyline.h>
#include <op_swept_parameter.h>
#include "gWindow.h"
#include "qt_openglwidget.h"
#include <alg_base.h>
#include <QDebug>
#include <cur_contour.h>

// Заменяем AddSketch(MbPlanarSection*) на AddSketch(MbContour*)
void g_window::AddSketch(MbContour* contour) {
    if (contour) {
        if (m_sceneWidget) {
            qDebug() << "Sketch received! Extruding...";
            
            // Создаем параметры для выдавливания (Extrusion)
            MbSweptData sweptData(MbPlacement3D::global, *contour);
            MbVector3D direction(0, 0, 50); // Выдавливаем вверх по Z на 50
            MbSNameMaker names;
            MbSolid* pSolid = nullptr;
            RPArray<MbSNameMaker> contoursNames; // Необходим для ExtrusionSolid

            // Строим тело выдавливания. Используем 9 аргументов для соответствия сигнатуре.
            MbResultType res = ::ExtrusionSolid(sweptData, direction, nullptr, nullptr, false, ExtrusionValues(), names, contoursNames, pSolid);
            
            if (res == rt_Success && pSolid) {
                SceneSegment* rootSegment = m_sceneWidget->sceneContent()->GetRootSegment();
                // Добавляем результат в сцену
                auto seg = new SceneSegment(GeometryFactory::Instance()->CreateMathRep(pSolid), rootSegment);
                
                // Задаем оранжевый цвет для наглядности
                auto materials = seg->GetMaterials();
                if (!materials.empty()) {
                    (*materials.begin())->SetDiffuse(Color(250, 150, 50));
                }

                m_sceneWidget->viewport()->ZoomToFit(m_sceneWidget->sceneContent()->GetBoundingBox());
                m_sceneWidget->update();
            } else {
                qDebug() << "ExtrusionSolid failed with code:" << res;
            }
        }
        // Удаляем контур после использования
        // delete contour;
    }
}


std::unique_ptr<QtVision::QtOpenGLSceneWidget> g_window::Create() {
    auto mathGeoms = std::make_unique<QtVision::QtOpenGLSceneWidget>();
    m_sceneWidget = mathGeoms.get(); // Сохраняем указатель на виджет
    mathGeoms->headToolbar();
    SceneSegment* rootSegment = mathGeoms->sceneContent()->GetRootSegment();
    Q_ASSERT(rootSegment != nullptr);
    QtVision::createProcessesCameraControls(mathGeoms->graphicsEngine());
    mathGeoms->viewport()->SetGradientBackgroundColour(QtVision::topColor, QtVision::bottomColor);
    mathGeoms->mainLight()->SetDoubleSided(true);
    std::vector<MbCartPoint> points = {
        // Дно (начинаем с центра, r=0)
        { 0.0, 0.0 },   // 1. Центр дна (ось вращения)
        { 0.5, 0.0 },   // 2. Край дна
        { 0.6, 0.1 },   // 3. Подъем от дна
        // Основная часть (корпус)
        { 0.7, 0.5 },    // 4. Расширение корпуса
        { 0.8, 5.0 },    // 5. Максимальная ширина
        { 0.75, 5.5 },   // 6. Сужение к плечу
        // Плечо
        { 0.5, 6.0 },   // 7. Начало плеча
        { 0.3, 6.5 },   // 8. Сужение плеча
        // Горлышко
        { 0.2, 7.0 },    // 9. Горлышко (внешняя стенка)
        { 0.15, 7.5 },   // 10. Верх горлышка
        { 0.15, 8.0 }    // 11. Край горлышка
    };
    auto* polyline = new MbPolyline(points, /*closed=*/true);
    MbCartPoint3D axisPoint(0.0, 0.0, 0.0);
    MbVector3D axisDir(0.0, 1.0, 0.0);
    MbAxis3D axis(axisPoint, axisDir);
    auto* contour = new MbContour();
    contour->AddSegment(polyline);
    MbSweptData sweptData(MbPlacement3D(), *contour);
    RevolutionValues params(360.0 * M_PI / 180.0, 0.0, 1);
    MbSNameMaker operNames;
    RPArray<MbSNameMaker> contoursNames;
    MbSolid* resultSolid = nullptr;
    MbResultType result = ::RevolutionSolid(sweptData, axis, params, operNames, contoursNames, resultSolid);
    SPtr<MbSolid> pSurface { resultSolid };
    auto segSinSurface = new SceneSegment(GeometryFactory::Instance()->CreateMathRep(pSurface), rootSegment);
    std::set<Material*> set = segSinSurface->GetMaterials();
    Q_ASSERT(set.size() == 1);
    (*set.begin())->SetDiffuse(Color(0, 148, 255));
    mathGeoms->viewport()->GetCamera()->SetViewOrientation(Orientation::IsoXYZ);
    mathGeoms->viewport()->ZoomToFit(mathGeoms->sceneContent()->GetBoundingBox());
    return mathGeoms;
}
