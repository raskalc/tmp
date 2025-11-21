///////////////////////////////////////////////////////////////////////////////
/**
  \file
  \brief \ru .
         \en .\~
*/
///////////////////////////////////////////////////////////////////////////////
#ifndef __QT_HEADSUPTOOLBAR_H
#define __QT_HEADSUPTOOLBAR_H

#include <QWidget>
#include <QMenu>
#include <QToolBar>
#include <QToolButton>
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

/* QtToolButton */
class QT_CLASS QtToolButton : public QToolButton
{
    Q_OBJECT
public:
    QtToolButton(QWidget* pParent = nullptr);
    virtual ~QtToolButton();
public:
    void setCurrentAction(QAction* pCurrentAction);
protected Q_SLOTS:
    void currentAction(bool);
protected:
    virtual bool event(QEvent* event) override;
    virtual void actionEvent(QActionEvent* event) override;
    virtual void paintEvent(QPaintEvent* event) override;
private:
    QAction* m_pCurrentAction;
    QMenu* m_pMenu;
};

/* QtAutoHideWindow */
class QT_CLASS QtAutoHideWindow : public QWidget
{
    Q_OBJECT
public:
    explicit QtAutoHideWindow(QWidget* pParent = nullptr);
    virtual ~QtAutoHideWindow();
public:
    QToolBar* toolBar() const { return m_pToolBar; }
    void setToolBar(QToolBar* pToolBar);
public:
    virtual bool eventFilter(QObject* watched, QEvent* event) override;
protected:
    void reposition();
protected:
    virtual void paintEvent(QPaintEvent* event) override;
    virtual void resizeEvent(QResizeEvent* event) override;
#if (QT_VERSION <= QT_VERSION_CHECK(6, 0, 0))
    virtual void enterEvent(QEvent* event) override;
#else
    virtual void enterEvent(QEnterEvent* event) override;
#endif
    virtual void leaveEvent(QEvent* event);
protected Q_SLOTS:
    void allowedAreasChanged(Qt::ToolBarAreas allowedAreas);
    void iconSizeChanged(const QSize& iconSize);
private:
    QToolBar* m_pToolBar;
private:
    Q_DISABLE_COPY(QtAutoHideWindow);
};

} // namespace QtVision

} // namespace VSN

#endif /* __QT_HEADSUPTOOLBAR_H */
