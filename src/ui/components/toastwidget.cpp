  ✏️   toastwidget.cpp  →  ToastWidget.h  ➜  toastwidget.h
#include "toastwidget.h"
#include <QHBoxLayout>
#include <QIcon>

// ── Static factory ────────────────────────────────────────────────────────────

void ToastWidget::show(QWidget*       parent,
                       const QString& message,
                       Type           type,
                       int            durationMs)
{
    // Ownership transferred to parent; self-destructs after animation
    new ToastWidget(parent, message, type, durationMs);
}

// ── Constructor ───────────────────────────────────────────────────────────────

ToastWidget::ToastWidget(QWidget*       parent,
                         const QString& message,
                         Type           type,
                         int            durationMs)
    : QFrame(parent)
{
    // ── Style by type ────────────────────────────────────────────────────────
    struct TypeStyle { QString bg; QString border; QString icon; };
    const TypeStyle styles[] = {
        { "#0F2610", "#9FE870", ":/icons/check.svg"   }, // Success
        { "#2E0F0F", "#E87070", ":/icons/x.svg"       }, // Error
        { "#2A2010", "#E8C870", ":/icons/alert.svg"   }, // Warning
    };
    const auto& s = styles[static_cast<int>(type)];

    setStyleSheet(QString(
                      "QFrame {"
                      "  background-color: %1;"
                      "  border: 1px solid %2;"
                      "  border-radius: 6px;"
                      "}"
                      ).arg(s.bg, s.border));

    // ── Layout ───────────────────────────────────────────────────────────────
    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 0, 14, 0);
    layout->setSpacing(10);

    // Icon
    auto* iconLabel = new QLabel(this);
    iconLabel->setPixmap(QIcon(s.icon).pixmap(16, 16));
    iconLabel->setFixedSize(16, 16);

    // Message text
    m_label = new QLabel(message, this);
    m_label->setStyleSheet(
        "color: #F5F5F5; font-size: 13px; background: transparent; border: none;"
        );
    m_label->setWordWrap(false);

    // Close button
    auto* closeBtn = new QLabel("✕", this);
    closeBtn->setStyleSheet(
        "color: #A8AEA8; font-size: 11px; background: transparent; border: none;"
        );
    closeBtn->setCursor(Qt::PointingHandCursor);

    layout->addWidget(iconLabel);
    layout->addWidget(m_label, 1);
    layout->addWidget(closeBtn);

    // ── Position ──────────────────────────────────────────────────────────────
    // Start below the visible area, slide up to resting position
    const int x      = parent->width()  - TOAST_W - MARGIN;
    const int restY  = parent->height() - TOAST_H - MARGIN;
    const int startY = parent->height() + TOAST_H;

    setGeometry(x, startY, TOAST_W, TOAST_H);
    setFixedSize(TOAST_W, TOAST_H);
    raise();
    QFrame::show();

    // ── Slide-in animation ────────────────────────────────────────────────────
    m_anim = new QPropertyAnimation(this, "geometry", this);
    m_anim->setDuration(220);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    m_anim->setStartValue(QRect(x, startY,  TOAST_W, TOAST_H));
    m_anim->setEndValue  (QRect(x, restY,   TOAST_W, TOAST_H));
    m_anim->start();

    // ── Auto-dismiss ──────────────────────────────────────────────────────────
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, [this, x, restY]() {
        slideOut();
    });
    m_timer->start(durationMs);

    // ── Manual dismiss on close label click ───────────────────────────────────
    closeBtn->installEventFilter(this);
}

void ToastWidget::slideOut()
{
    m_timer->stop();
    const QRect current = geometry();
    const int   exitY   = current.y() + TOAST_H + MARGIN;

    auto* outAnim = new QPropertyAnimation(this, "geometry", this);
    outAnim->setDuration(180);
    outAnim->setEasingCurve(QEasingCurve::InCubic);
    outAnim->setStartValue(current);
    outAnim->setEndValue(QRect(current.x(), exitY, TOAST_W, TOAST_H));
    connect(outAnim, &QPropertyAnimation::finished, this, &QObject::deleteLater);
    outAnim->start();
}

void ToastWidget::slideIn()
{
    // Already handled in constructor — exposed for potential future re-use
