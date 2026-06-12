#ifndef TOASTWIDGET_H
#define TOASTWIDGET_H

#include <QFrame>
#include <QLabel>
#include <QPropertyAnimation>
#include <QTimer>

/**
 * ToastWidget — slide-in notification overlay.
 * Appears in the bottom-right of the parent window,
 * animates in, holds for durationMs, then slides out
 * and self-destructs via deleteLater().
 *
 * Usage:
 *   ToastWidget::show(this, "Asset saved successfully.");
 *   ToastWidget::show(this, "Failed to save.", ToastWidget::Error);
 *
 * Mirror of: shadcn/ui Sonner toaster component.
 */
class ToastWidget : public QFrame
{
    Q_OBJECT

public:
    enum Type { Success, Error, Warning };

    static void show(QWidget*       parent,
                     const QString& message,
                     Type           type       = Success,
                     int            durationMs = 3000);

private:
    explicit ToastWidget(QWidget*       parent,
                         const QString& message,
                         Type           type,
                         int            durationMs);

    void slideIn();
    void slideOut();

    QLabel*             m_label;
    QPropertyAnimation* m_anim;
    QTimer*             m_timer;

    static constexpr int TOAST_W = 320;
    static constexpr int TOAST_H = 52;
    static constexpr int MARGIN  = 20;
};

#endif // TOASTWIDGET_H