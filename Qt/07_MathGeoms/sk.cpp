#include <QDebug>
#include <vsn_gridgeometry.h>
#include <vsn_scenecontent.h>
#include "sk.h"
#include "editor.h"
#include "view.h"
#include <cur_arc.h>
#include <cur_line.h>
#include <cur_line_segment.h>
#include <QLabel>
#include <cur_contour.h> // Включаем для MbContour и MbCurve
#include <QPushButton>
#include <QButtonGroup>
#include <QResizeEvent>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGroupBox>
#include <vsn_geometryfactory.h>
#include <vsn_sketch.h>
#include <vsn_geometryrep.h>

namespace {
static const int TOOL_NONE = 0;
static const int TOOL_POINT = 1;
static const int TOOL_CIRCLE = 2;
static const int TOOL_LINE = 3;
static const int TOOL_CURVE = 4;   // Будет реализована как ломаная линия
void ClearSegment(SceneSegment* segment) {}
}   // namespace

ObjectList<MathSketch*> InitScene(SceneContent& scene, Viewport& viewport) {
    // Create grid
    GridGeometry* pGrid = new GridGeometry(GridGeometry::XYPlane, viewport);
    pGrid->SetFirstAxisColor(Color(200, 50, 50));
    pGrid->SetSecondAxisColor(Color(50, 200, 50));

    new SceneSegment(new GeometryRep(pGrid), scene.GetRootSegment());

    MathSketch* sketchDefault = VSN::GeometryFactory::Instance()->CreateMathSketch(nullptr);
    MathSketch* sketchCustom = VSN::GeometryFactory::Instance()->CreateMathSketch(nullptr);
    auto sgDefault = new SceneSegment(sketchDefault, scene.GetRootSegment());
    sgDefault->SetRenderLayer(1);
    auto sgCustom = new SceneSegment(sketchCustom, scene.GetRootSegment());
    sgCustom->SetRenderLayer(1);

    ObjectList<MathSketch*> listSketch;
    listSketch << sketchDefault;
    listSketch << sketchCustom;
    return listSketch;
}

std::unique_ptr<ExampleWidget> Sketch::CreateSketch(OnSketchTo3D callback) {
    // Переменная для хранения активного инструмента
    struct ToolState {
        int selected_tool;
        bool is_first_click;
        MbCartPoint first_point;
        std::shared_ptr<VSN::MathSketchPoint> selected_point = nullptr; // Выбранная точка для редактирования
    };
    auto state = std::make_shared<ToolState>(ToolState{ TOOL_NONE, false, MbCartPoint(), nullptr });

    // --- Добавленные переменные для логики построения (состояние) ---

    auto* pView = new SceneView();
    auto example = std::make_unique<ExampleWidget>("Sketch mode", pView);
    // Создание сцены
    ObjectList<MathSketch*> lstSketch = InitScene(*pView->sceneContent(), *pView->viewport());

    auto* editor = new SketchEditor(lstSketch);
    MathSketch* pSketch = editor->GetSketch().front();   // Основной эскиз (первый в списке)

    // --- Создание сегмента для предварительного просмотра (Preview) ---
    MathSketch* pPreviewSketch = VSN::GeometryFactory::Instance()->CreateMathSketch(nullptr);
    SceneSegment* pPreviewSegment = new SceneSegment(pPreviewSketch, pView->sceneContent()->GetRootSegment());
    pPreviewSegment->SetRenderLayer(2);

    // Установка цвета для предпросмотра
    // Для лучшего превью используем более яркий цвет
    pPreviewSegment->SetColorPresentationMaterial(Color(255, 0, 0));

    QVBoxLayout* qvboxleft = qobject_cast<QVBoxLayout*>(example->children().at(0)->children().at(0));

    QPushButton* btnNone = new QPushButton(QIcon(":/icons/none.png"), "Disable");
    QPushButton* btnDot = new QPushButton(QIcon(":/icons/dot.png"), "Point");
    QPushButton* btnCircle = new QPushButton(QIcon(":/icons/circle.png"), "Circle");
    QPushButton* btnLine = new QPushButton(QIcon(":/icons/line.png"), "Line");
    QPushButton* btnCurve = new QPushButton(QIcon(":/icons/curve.png"), "Curve");

    // Добавляем в layout
    qvboxleft->addWidget(btnNone);
    qvboxleft->addWidget(btnDot);
    qvboxleft->addWidget(btnCircle);
    qvboxleft->addWidget(btnLine);
    qvboxleft->addWidget(btnCurve);

    // Добавляем кнопку переноса
    QPushButton* btnTo3D = new QPushButton("To 3D");
    qvboxleft->addWidget(btnTo3D);

    // --- UI для редактирования координат ---
    QGroupBox* grpCoords = new QGroupBox("Selected Point", example.get());
    QFormLayout* layoutCoords = new QFormLayout(grpCoords);
    
    QDoubleSpinBox* spinX = new QDoubleSpinBox();
    spinX->setRange(-10000.0, 10000.0);
    spinX->setSingleStep(1.0);
    
    QDoubleSpinBox* spinY = new QDoubleSpinBox();
    spinY->setRange(-10000.0, 10000.0);
    spinY->setSingleStep(1.0);

    QPushButton* btnApply = new QPushButton("Apply / Rebuild");

    layoutCoords->addRow("X:", spinX);
    layoutCoords->addRow("Y:", spinY);
    layoutCoords->addRow(btnApply);
    
    qvboxleft->addWidget(grpCoords);
    
    // Скрываем группу по умолчанию, пока не выбрана точка
    grpCoords->setVisible(false);

    // --- Логика кнопки Apply (Перестроение точки) ---
    QObject::connect(btnApply, &QPushButton::clicked, [state, pSketch, spinX, spinY, pView]() {
            if (state->selected_point && pSketch) {
                MbCartPoint oldPos = state->selected_point->GetPoint();
                MbCartPoint newPos(spinX->value(), spinY->value());
            
                // Чтобы удалить элемент, так как нет прямого метода Remove/Delete,
                // мы соберем все элементы, которые НУЖНО оставить, очистим эскиз и добавим их обратно.
                std::vector<std::shared_ptr<VSN::SketchItem>> itemsToKeep;
                
                int count = pSketch->GetCountItems();
                for (int i = 0; i < count; ++i) {
                    auto item = pSketch->GetItem(i);
                    
                    // Пропускаем редактируемую точку
                    if (item == state->selected_point) continue;

                    // Пропускаем визуальный кружок этой точки
                    if (auto pCurveItem = std::dynamic_pointer_cast<VSN::MathSketchCurve>(item)) {
                        // Безопасное приведение типа и проверка
                        const MbCurve* pCurve = &pCurveItem->GetCurve();
                        if (pCurve && pCurve->IsA() == pt_Arc) {
                             const MbArc* pArc = static_cast<const MbArc*>(pCurve);
                             // Если это маленький кружок вокруг старой позиции - пропускаем
                             if (pArc->GetRadius() < 10.0 && pArc->GetCentre().DistanceToPoint(oldPos) < 0.001) {
                                 continue;
                             }
                        }
                    }
                    
                    itemsToKeep.push_back(item);
                }

                // Очищаем эскиз
                pSketch->Clear();

                // Возвращаем старые элементы
                for (const auto& item : itemsToKeep) {
                    pSketch->AddItem(item);
                }

                // Добавляем обновленную точку
                auto pNewPoint = std::make_shared<VSN::MathSketchPoint>(newPos);
                pSketch->AddItem(pNewPoint);
                state->selected_point = pNewPoint; // Обновляем выделение

                // Добавляем новый визуальный кружок
                double visRadius = 3.0 / pView->viewport()->GetScale(); 
                SPtr<const MbCurve> pVisArc = SPtr<const MbCurve>(new MbArc(newPos, visRadius, 0.0, 2.0 * M_PI, 0));
                pSketch->AddItem(std::make_shared<VSN::MathSketchCurve>(pVisArc));

                pView->update();
            }
        });

    // --- Логика кнопки To 3D ---
        QObject::connect(btnTo3D, &QPushButton::clicked, [pSketch, callback]() {
            if (!pSketch || !callback) return;

            MbContour* pContour = new MbContour();
            int count = pSketch->GetCountItems();
            bool hasGeometry = false;

            for (int i = 0; i < count; ++i) {
                auto item = pSketch->GetItem(i);
                // Извлекаем кривые из скетча
                if (auto pCurveItem = std::dynamic_pointer_cast<VSN::MathSketchCurve>(item)) {
                    const MbCurve* curve = &pCurveItem->GetCurve();
                    if (curve) {
                        // Дублируем кривую. Используем C-style cast для надежности, 
                        // так как Duplicate возвращает базовый класс (MbPlaneItem* или MbItem*)
                        MbCurve* pNewCurve = (MbCurve*)(&curve->Duplicate());
                        if (pNewCurve) {
                            pContour->AddSegment(pNewCurve);
                            hasGeometry = true;
                        }
                    }
                }
            }

            if (hasGeometry) {
                callback(pContour);
            } else {
                delete pContour;
            }
        });

    // --- Настройка кнопок инструментов ---
    QButtonGroup* toolGroup = new QButtonGroup(example.get());
    toolGroup->setExclusive(true);

    auto setupToolButton = [&](QPushButton* btn, int toolId) {
        btn->setIconSize(QSize(24, 24));
        btn->setStyleSheet("text-align: left; padding: 4px; font-size: 13px;");
        btn->setCheckable(true);
        toolGroup->addButton(btn, toolId);
    };

    setupToolButton(btnNone, TOOL_NONE);
    setupToolButton(btnDot, TOOL_POINT);
    setupToolButton(btnCircle, TOOL_CIRCLE);
    setupToolButton(btnLine, TOOL_LINE);
    setupToolButton(btnCurve, TOOL_CURVE);

    btnNone->setChecked(true);   // Инструмент по умолчанию

    // Функция очистки превью (теперь через удаление сегмента)
    auto clearPreview = [pPreviewSketch]() {
        if (pPreviewSketch) {
            pPreviewSketch->Clear();
        }
    };

    // --- Функция магнита (Snapping) ---
    auto snapToPoint = [pSketch, editor](MbCartPoint& currentPoint, double threshold) {
            if (!pSketch) return;
            double minDist = threshold;
            bool found = false;
            MbCartPoint bestPoint;

            // Перебираем все элементы эскиза
            int count = editor->GetSketch()[0]->GetCountItems();
            for (int i = 0; i < count; i++) {
                auto item = editor->GetSketch()[0]->GetItem(i);
                // Проверка точек (MathSketchPoint)
                if (auto pPointItem = std::dynamic_pointer_cast<VSN::MathSketchPoint>(item)) {
                    double d = currentPoint.DistanceToPoint(pPointItem->GetPoint());
                    if (d < minDist) {
                        minDist = d;
                        bestPoint = pPointItem->GetPoint();
                        found = true;
                    }
                }
                // Проверка концов кривых (MathSketchCurve)
                else if (auto pCurveItem = std::dynamic_pointer_cast<VSN::MathSketchCurve>(item)) {
                    const MbCurve* curve = &pCurveItem->GetCurve();
                    if (curve) {
                        MbCartPoint p1, p2;
                        curve->GetLimitPoint(1, p1); // Начало
                        curve->GetLimitPoint(2, p2); // Конец
                    
                        double d1 = currentPoint.DistanceToPoint(p1);
                        if (d1 < minDist) { minDist = d1; bestPoint = p1; found = true; }
                    
                        double d2 = currentPoint.DistanceToPoint(p2);
                        if (d2 < minDist) { minDist = d2; bestPoint = p2; found = true; }
                    }
                }
            }

            if (found) {
                currentPoint = bestPoint;
            }
        };

    // Обновление переменной выбранного инструмента и сброс состояния
    QObject::connect(toolGroup, QOverload<int>::of(&QButtonGroup::idClicked), [state, clearPreview, grpCoords, pView](int id) {
        state->selected_tool = id;
        state->is_first_click = true;
        state->selected_point = nullptr; // Сброс выделенной точки при смене инструмента
        grpCoords->setVisible(false);    // Скрываем панель свойств
        clearPreview();
        pView->update();
    });

    // --- Добавление метки координат (QLabel) ---
    auto coordLabel = new QLabel(pView);
    coordLabel->setAutoFillBackground(true);
    coordLabel->setStyleSheet(
        "background-color: rgba(240, 240, 240, 200); padding: 3px; border: 1px solid #555; border-radius: 3px; "
        "font-size: 11px;");
    coordLabel->setText("X: --, Y: --");
    coordLabel->move(10, pView->height() - coordLabel->height() - 10);
    coordLabel->show();

    // Обновление позиции метки при изменении размера окна
    QObject::connect(pView, &SceneView::resized, [pView, coordLabel]() {
        coordLabel->move(10, pView->height() - coordLabel->sizeHint().height() - 10);
    });

    // --- Обработчик hover3D (для подсветки, координат и PREVIEW) ---
    QObject::connect(
        pView, &SceneView::hover3D, [editor, pView, coordLabel, pSketch, pPreviewSketch, state, clearPreview, snapToPoint](const MbLine3D& line) {
            MbCartPoint3D placePoint;
            double t;
            double trapSize = 10.0 / pView->viewport()->GetScale(); // Увеличим зону захвата для магнита
            MbPlacement3D place(pSketch->GetPlacement());

            // Очистка сегмента превью перед отрисовкой
            clearPreview();
            pPreviewSketch->SetPlacement(place);

            if (place.LineIntersectionPoint(line.GetOrigin(), line.GetDirection(), placePoint, t)) {
                MbCartPoint sketchPoint(placePoint.x, placePoint.y);   // 2D-координаты

                // --- Применяем магнит ---
                snapToPoint(sketchPoint, trapSize);

                // Обновление метки координат
                coordLabel->setText(QString("X: %1, Y: %2").arg(sketchPoint.x, 0, 'f', 2).arg(sketchPoint.y, 0, 'f', 2));
                coordLabel->adjustSize();

                // --- Логика PREVIEW (Используем MathSketchCurve с временными 2D-кривыми) ---
                if (!state->is_first_click) {
                    SPtr<const MbCurve> pPreviewCurve;
                    switch (state->selected_tool) {
                        case TOOL_LINE: {
                            pPreviewCurve = SPtr<const MbCurve>(new MbLineSegment(state->first_point, sketchPoint));
                            break;
                        }
                        case TOOL_CURVE:   // Используем ту же логику превью для ломаной/линии
                        {
                            // Временная 2D-линия для предпросмотра
                            pPreviewCurve = SPtr<const MbCurve>(new MbLineSegment(state->first_point, sketchPoint));
                            break;
                        }
                        case TOOL_CIRCLE: {
                            // Временная 2D-окружность (MbArc) для предпросмотра
                            double radius = state->first_point.DistanceToPoint(sketchPoint);
                            // Создаем MbArc как полную окружность: центр, радиус, 0 и 2*PI.
                            // Используем явный конструктор SPtr.
                            pPreviewCurve =
                                SPtr<const MbCurve>(new MbArc(state->first_point, radius, 0.0, 2.0 * M_PI, 0));
                            break;
                        }
                        default:
                            break;
                    }

                    if (pPreviewCurve) {
                        // Оборачиваем 2D-кривую в MathSketchCurve и добавляем в сегмент
                        auto* pPreviewItem = new VSN::MathSketchCurve(pPreviewCurve);
                        pPreviewSketch->AddItem(std::shared_ptr<SketchItem>(pPreviewItem));
                        qDebug() << "Tool selected:" << state->selected_tool;
                    }
                }

                // Выполняем Hit-testing и подсветку (для привязок)
                editor->HitTest({ placePoint.x, placePoint.y }, trapSize);
                editor->Highlight();
            } else {
                // Курсор вне плоскости эскиза
                coordLabel->setText("X: --, Y: --");
                editor->HitTest(MbCartPoint(0, 0), -1);
                editor->Highlight();
            }
            pView->update();
        });

    // --- Обработчик select3D (для создания точки, линии, окружности или выделения) ---
    QObject::connect(
        pView, &SceneView::select3D,
        [editor, pView, coordLabel, pSketch, state, clearPreview, snapToPoint, grpCoords, spinX, spinY](const MbLine3D& line) {
            // Вычисляем точку пересечения с плоскостью
            MbCartPoint3D placePoint;
            double t;
            MbPlacement3D place(pSketch->GetPlacement());
            double trapSize = 10.0 / pView->viewport()->GetScale();

            if (!place.LineIntersectionPoint(line.GetOrigin(), line.GetDirection(), placePoint, t)) {
                // Если кликнули в пустоту - сбрасываем выделение UI
                state->selected_point = nullptr;
                grpCoords->setVisible(false);
                return;
            }

            MbCartPoint sketchPoint(placePoint.x, placePoint.y);
            
            // --- Применяем магнит перед созданием ---
            snapToPoint(sketchPoint, trapSize);

            switch (state->selected_tool) {
                case TOOL_POINT: {
                    // Логическая точка
                    std::shared_ptr<VSN::SketchItem> pSketchItem = std::make_shared<VSN::MathSketchPoint>(sketchPoint);
                    if (pSketch) {
                        pSketch->AddItem(pSketchItem);
                        
                        // --- ВИЗУАЛИЗАЦИЯ ТОЧКИ ---
                        // Создаем маленький визуальный кружок вокруг точки, чтобы её было видно
                        double visRadius = 3.0 / pView->viewport()->GetScale(); 
                        SPtr<const MbCurve> pVisArc = SPtr<const MbCurve>(new MbArc(sketchPoint, visRadius, 0.0, 2.0 * M_PI, 0));
                        pSketch->AddItem(std::make_shared<VSN::MathSketchCurve>(pVisArc));
                    }
                    state->is_first_click = true;
                    clearPreview();
                    break;
                }

                case TOOL_LINE: {
                    if (state->is_first_click) {
                        // Первый клик: Сохраняем первую точку
                        state->first_point = sketchPoint;
                        state->is_first_click = false;
                    } else {
                        // Второй клик: Создаем линию (MbLine) и оборачиваем ее в MathSketchCurve
                        SPtr<const MbCurve> pMbLine = SPtr<const MbCurve>(new MbLineSegment(state->first_point, sketchPoint));
                        std::shared_ptr<VSN::SketchItem> pSketchItem = std::make_shared<VSN::MathSketchCurve>(pMbLine);

                        if (pSketch) {
                            pSketch->AddItem(pSketchItem);
                        }
                        state->is_first_click = true;
                        clearPreview();
                    }
                    break;
                }

                case TOOL_CURVE: {
                    if (state->is_first_click) {
                        state->first_point = sketchPoint;
                        state->is_first_click = false;
                        std::shared_ptr<VSN::SketchItem> pSketchPoint =
                            std::make_shared<VSN::MathSketchPoint>(sketchPoint);
                        if (pSketch) {
                            pSketch->AddItem(pSketchPoint);
                        }
                    } else {
                        SPtr<const MbCurve> pMbLine = SPtr<const MbCurve>(new MbLineSegment(state->first_point, sketchPoint));
                        std::shared_ptr<VSN::SketchItem> pSketchItem = std::make_shared<VSN::MathSketchCurve>(pMbLine);

                        if (pSketch) {
                            pSketch->AddItem(pSketchItem);
                            std::shared_ptr<VSN::SketchItem> pSketchPoint =
                                std::make_shared<VSN::MathSketchPoint>(sketchPoint);
                            pSketch->AddItem(pSketchPoint);
                        }
                        state->first_point = sketchPoint;
                    }
                    break;
                }

                case TOOL_CIRCLE: {
                    if (state->is_first_click) {
                        state->first_point = sketchPoint;
                        state->is_first_click = false;
                    } else {
                        double radius = state->first_point.DistanceToPoint(sketchPoint);
                        SPtr<const MbCurve> pMbArc =
                            SPtr<const MbCurve>(new MbArc(state->first_point, radius, 0.0, 2.0 * M_PI, 0));
                        std::shared_ptr<VSN::SketchItem> pSketchItem = std::make_shared<VSN::MathSketchCurve>(pMbArc);

                        if (pSketch) {
                            pSketch->AddItem(pSketchItem);
                        }
                        state->is_first_click = true;     // Сбрасываем состояние
                        clearPreview();   // Очистка превью
                    }
                    break;
                }

                case TOOL_NONE:
                default: {
                        // Логика выделения
                        editor->HitTest(sketchPoint, trapSize);
                        editor->Select();
                    
                        // --- Логика выбора точки для редактирования ---
                        state->selected_point = nullptr;
                        bool foundPoint = false;
                    
                        // Ищем точку, близкую к клику (аналог магнита, но для выделения объекта)
                        int count = pSketch->GetCountItems();
                        for (int i = 0; i < count; ++i) {
                             auto item = pSketch->GetItem(i);
                             if (auto pPointItem = std::dynamic_pointer_cast<VSN::MathSketchPoint>(item)) {
                                 if (pPointItem->GetPoint().DistanceToPoint(sketchPoint) < trapSize) {
                                     state->selected_point = pPointItem;
                                     foundPoint = true;
                                     break;
                                 }
                             }
                        }

                        if (foundPoint && state->selected_point) {
                            grpCoords->setVisible(true);
                            spinX->setValue(state->selected_point->GetPoint().x);
                            spinY->setValue(state->selected_point->GetPoint().y);
                        } else {
                            grpCoords->setVisible(false);
                        }

                        // Если была какая-то незавершенная операция, сбрасываем ее.
                        state->is_first_click = true;
                        clearPreview();
                        break;
                    }
                }

                pView->update();
            });

    pView->ZoomToFit();

    return example;
}
