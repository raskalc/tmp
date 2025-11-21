#pragma once

#include "qt_openglwidget.h"
#include <memory>
#include <cur_contour.h>

class QDoubleSpinBox;
class QPushButton;

class g_window
{
    QtVision::QtOpenGLSceneWidget* m_sceneWidget = nullptr;
    
    // Данные для интерактивного выдавливания
    MbContour* m_tempContour = nullptr;       // Сохраняем контур
    SceneSegment* m_previewSegment = nullptr; // Сегмент предпросмотра
    QDoubleSpinBox* m_spinHeight = nullptr;   // Виджет настройки высоты
    QPushButton* m_btnApply = nullptr;        // Кнопка подтверждения

    public:
        std::unique_ptr<QtVision::QtOpenGLSceneWidget> Create();
        void AddSketch(MbContour* contour);

    private:
        // Метод для построения/обновления тела
        void BuildSolid(double height, bool isPreview);
        // Метод фиксации результата
        void OnApply();
};
