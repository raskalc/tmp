#ifndef __VSN_EDITORFACTORYPRIVATE_H
#define __VSN_EDITORFACTORYPRIVATE_H

#include <QWidget>
#include <QColor>
#include <QLabel>
#include <QFont>
#include <QLineEdit>
#include <QToolButton>
#include <vsn_global.h>

/* ColorEditWidget */
class ColorEditWidget : public QWidget
{
    Q_OBJECT
public:
    ColorEditWidget(QWidget* parent);
public:
    bool eventFilter(QObject* obj, QEvent* ev);
public Q_SLOTS:
    void setValue(const QColor& value);
private Q_SLOTS:
    void buttonClicked();
Q_SIGNALS:
    void valueChanged(const QColor& value);
private:
    QColor m_color;
    QLabel* m_pixmapLabel;
    QLabel* m_label;
    QToolButton* m_button;
};

/* QtCharEdit */
class QtCharEdit : public QWidget
{
    Q_OBJECT
public:
    QtCharEdit(QWidget* parent = 0);

    QChar value() const;
    bool eventFilter(QObject* o, QEvent* e);
public Q_SLOTS:
    void setValue(const QChar& value);
Q_SIGNALS:
    void valueChanged(const QChar& value);
protected:
    void focusInEvent(QFocusEvent* e);
    void focusOutEvent(QFocusEvent* e);
    void keyPressEvent(QKeyEvent* e);
    void keyReleaseEvent(QKeyEvent* e);
    bool event(QEvent* e);
private slots:
    void slotClearChar();
private:
    void handleKeyEvent(QKeyEvent* e);
private:
    QChar m_value;
    QLineEdit* m_lineEdit;
};

/* FontEditWidget */
class FontEditWidget : public QWidget
{
    Q_OBJECT
public:
    FontEditWidget(QWidget* parent);
public:
    bool eventFilter(QObject* obj, QEvent* ev);
public Q_SLOTS:
    void setValue(const QFont& value);
private Q_SLOTS:
    void buttonClicked();
Q_SIGNALS:
    void valueChanged(const QFont& value);
private:
    QFont m_font;
    QLabel* m_pixmapLabel;
    QLabel* m_label;
    QToolButton* m_button;
};


#endif /* __VSN_EDITORFACTORYPRIVATE_H */
