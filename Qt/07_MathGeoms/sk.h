#pragma once
#include "qexampletools.h"
#include <functional>
#include <cur_contour.h>

// Callback принимает указатель на MbContour.
// Используем #include <cur_contour.h> вместо forward declaration.
using OnSketchTo3D = std::function<void(MbContour*)>;

class Sketch
{
    public:
    static std::unique_ptr<ExampleWidget> CreateSketch(OnSketchTo3D callback = nullptr);
};
