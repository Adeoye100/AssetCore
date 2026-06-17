#pragma once
#include <QFrame>
#include <QLabel>
#include <QPropertyAnimation>
#include <QTimer>

class ToastWidget : public QFrame
{
    Q_OBJECT
public:
    enum Type { Success, Error, Warning, Info };

    static void show(QWidget* parent,
                     const QString& message,
                     Type type = Success,
                     int durationMs = 3000);

private slots:
    void slideOut();
    void slideIn();

private:
    explicit ToastWidget(QWidget* parent,
                         const QString& message,
                         Type type, int durationMs);
    QLabel* m_label;
    QPropertyAnimation* m_anim;
    QTimer* m_timer;
};