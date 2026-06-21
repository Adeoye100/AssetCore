#include "toastwidget.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QEasingCurve>

void ToastWidget::show(QWidget* parent, const QString& message,
                       Type type, int durationMs)
{
    new ToastWidget(parent, message, type, durationMs);
}

ToastWidget::ToastWidget(QWidget* parent, const QString& message,
                         Type type, int durationMs)
    : QFrame(parent)
{
    qDebug() << "ToastWidget constructor -- message:" << message << "isEmpty:" << message.isEmpty();
    QString bg, border;
    switch (type) {
        case Success: bg="#1A3A10"; border="#9FE870"; break;
        case Error:   bg="#3A1010"; border="#E87070"; break;
        case Warning: bg="#3A2E10"; border="#E8C870"; break;
        case Info:    bg="#0D2035"; border="#70B8E8"; break;
    }
    setStyleSheet(QString("QFrame{background:%1;border:1px solid %2;"
                          "border-radius:8px;padding:12px 20px;}")
                  .arg(bg, border));

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* dot = new QLabel("*", this);
    dot->setStyleSheet(QString("color:%1;font-size:8px;").arg(border));
    dot->setFixedWidth(10);
    dot->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    m_label = new QLabel(message, this);
    m_label->setStyleSheet("color:#F5F5F5;font-size:13px;background:transparent;");
    m_label->setWordWrap(true);
    m_label->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);

    layout->addWidget(dot);
    layout->addWidget(m_label, 1);
    layout->setAlignment(dot, Qt::AlignTop);

    const int w = 320, h = 52;
    int x      = parent->width()  - w - 24;
    int startY = parent->height();
    int endY   = parent->height() - h - 24;

    setGeometry(x, startY, w, h);
    raise();
    QFrame::show();

    m_anim = new QPropertyAnimation(this, "geometry", this);
    m_anim->setDuration(250);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    m_anim->setStartValue(QRect(x, startY, w, h));
    m_anim->setEndValue(QRect(x, endY, w, h));
    m_anim->start();

    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, [this, x, endY, w, h]() {
        m_anim->setStartValue(QRect(x, endY, w, h));
        m_anim->setEndValue(QRect(x, endY + 80, w, h));
        connect(m_anim, &QPropertyAnimation::finished,
                this, &QObject::deleteLater);
        m_anim->start();
    });
    m_timer->start(durationMs);
}
