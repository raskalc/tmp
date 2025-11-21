///////////////////////////////////////////////////////////////////////////////
/**
  \file
  \brief \ru .
         \en .\~
*/
///////////////////////////////////////////////////////////////////////////////
#ifndef __QT_COLOR_BUTTON_H
#define __QT_COLOR_BUTTON_H

#include <QPushButton>
#include <QColor>
#include <qt_visiondef.h>

/** \brief \ru ВНИМАНИЕ! Этот файл не является частью API Vision. Он необходим для иллюстрации использования
               ядра Vision с библиотекой Qt и ее классами. Этот заголовочный файл может изменяться от версии
               к версии без предупреждения или полностью удаляться.
           \en WARNING! The file is not a part of API Vision. It is needed to illustrate how to use the Vision kernel
               with Qt library and its classes. This header file can be changed from a version to a version with
               no warning or completely deleted.\~
*/

namespace VSN {

namespace QtVision {

/* ColorButton */
class QT_CLASS ColorButton : public QPushButton
{
    Q_OBJECT
public:
    ColorButton(QWidget* pParent = nullptr, QColor color = QColor(255, 255, 255));
    virtual ~ColorButton();
public:
    QColor GetColor() const;
    void SetColor(const QColor& color);
public:
    virtual void paintEvent(QPaintEvent* event) override;
Q_SIGNALS:
    void chooseColor(const QColor& color);
private slots:
    void chooseOtherColor();
private:
    QColor m_selectColor;
};

} // namespace QtVision

} // namespace VSN

#endif /* __QT_COLOR_BUTTON_H */
