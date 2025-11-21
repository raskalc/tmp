////////////////////////////////////////////////////////////////////////////////
/** 
  \file
  \brief \ru Примеры процессов и моделей виджетов.
         \en examples of widget models and processes. \~
*/
////////////////////////////////////////////////////////////////////////////////
#ifndef __UTILS_H
#define __UTILS_H

#include <QObject>
#include <vsn_prchangewidget.h>
#include <vsn_widgetmodels.h>

namespace VSN {

enum DefaultItems
{
    Origin = 0,
    wRight,
    wTop,
    wFront,
    wLeft,
    wBottom,
    wRear,
    TorusX,
    TorusY,
    TorusZ,
};

class DefaultModles
{
public:
    //static Widget3DModelPtr boxModel;
    static const Widget3DModelPtr baseModel;
    static const Widget3DModelPtr rotateModel;
    static const Widget3DModelPtr directModel;
    static const Widget3DModelPtr pointModel;
    static const std::shared_ptr<WidgetCanvasModel> rectModel;
    static const std::shared_ptr<WidgetCanvasModel> positionModel;

    static const Widget3DModelPtr GetBoxModel();
};

class DefaultProcesses
{
public:
    static const WidgetProcessPtr spaceMove;
    static const WidgetProcessPtr xlocalMove;
    static const WidgetProcessPtr ylocalMove;
    static const WidgetProcessPtr zlocalMove;

    static const WidgetProcessPtr xylocalMove;

    static const WidgetProcessPtr xRotate;
    static const WidgetProcessPtr yRotate;
    static const WidgetProcessPtr zRotate;
};

WidgetProcessPtr createCurveMoveProcess(SPtr<const MbCurve3D> curve, bool local = true);
WidgetProcessPtr createSurfaceMoveProcess(SPtr<const MbSurface> surface, bool local = true);
WidgetProcessPtr createTouchProcess(WidgetProcessPtr otherProcess, Node * owner = nullptr);

} // namespace VSN

#endif