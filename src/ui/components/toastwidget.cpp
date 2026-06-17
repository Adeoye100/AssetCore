#include "toastwidget.h"
#include <QHBoxLayout>
#include <QIcon>
#include <QPushButton>

const int TOAST_W = 300;
const int TOAST_H = 60;
const int MARGIN = 20;

void ToastWidget::show(QWidget* parent,
                       const QString& message,
                       Type           type,
                       int            durationMs)
{
    new ToastWidget(parent, message, type, durationMs);
}

ToastWidget::ToastWidget(QWidget* parent,
                         const QString& message,
                         Type           type,
                         int            durationMs)
    : QFrame(parent)
{
    struct TypeStyle { QString bg; QString border; QString icon; };
    const TypeStyle styles[] = {
        { "#0F2610", "#9FE870", ":/icons/check.svg"         }, // Success
        { "#2E0F0F", "#E87070", ":/icons/x.svg"             }, // Error
        { "#2A2010", "#E8C870", ":/icons/alert-triangle.svg"}, // Warning
        { "#0F1E2E", "#70AEE8", ":/icons/info.svg"          }  // Info
    };
    const auto& s = styles[static_cast<int>(type)];

    setStyleSheet(QString(
                      "QFrame {"
                      "  background-color: %1;"
                      "  border: 1px solid %2;"
                      "  border-radius: 6px;"
                      "}"
                      ).arg(s.bg, s.border));

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 0, 14, 0);
    layout->setSpacing(10);

    auto* iconLabel = new QLabel(this);
    iconLabel->setPixmap(QIcon(s.icon).pixmap(16, 16));
    iconLabel->setFixedSize(16, 16);

    m_label = new QLabel(message, this);
    m_label->setStyleSheet(
        "color: #F5F5F5; font-size: 13px; background: transparent; border: none;"
        );
    m_label->setWordWrap(false);

    auto* closeBtn = new QPushButton("x", this);
    closeBtn->setFixedSize(18, 18);
    closeBtn->setStyleSheet(
        "color: #A8AEA8; font-size: 11px; background: transparent; border: none;"
        );
    closeBtn->setCursor(Qt::PointingHandCursor);

    layout->addWidget(iconLabel);
    layout->addWidget(m_label, 1);
    layout->addWidget(closeBtn);

    const int x      = parent->width()  - TOAST_W - MARGIN;
    const int restY  = parent->height() - TOAST_H - MARGIN;
    const int startY = parent->height() + TOAST_H;

    setGeometry(x, startY, TOAST_W, TOAST_H);
    setFixedSize(TOAST_W, TOAST_H);
    raise();
    QFrame::show();

    m_anim = new QPropertyAnimation(this, "geometry", this);
    m_anim->setDuration(220);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    m_anim->setStartValue(QRect(x, startY, TOAST_W, TOAST_H));
    m_anim->setEndValue  (QRect(x, restY,  TOAST_W, TOAST_H));
    m_anim->start();

    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, [this]() { slideOut(); });
    m_timer->start(durationMs);

    connect(closeBtn, &QPushButton::clicked, this, &ToastWidget::slideOut);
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
    connect(outAnim, &QPropertyAnimation::finished,
            this, &QObject::deleteLater);
    outAnim->start();
}

void ToastWidget::slideIn()
{
    // Triggered automatically by geometry animation initialization logic
}