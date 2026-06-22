#include "KpiCard.h"
#include <QPainter>
#include <QRadialGradient>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QEasingCurve>

KpiCard::KpiCard(const QString& label, int value, const QString& subtitle,
                 const QColor& accentColor, QWidget* parent)
    : QFrame(parent), m_label(label), m_value(value), m_subtitle(subtitle), m_accentColor(accentColor)
{
    setObjectName("KpiCard");
    setMouseTracking(true);
    setAttribute(Qt::WA_Hover, true);
    setFixedSize(220, 120); // typical card size

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(4);

    // Top row: Label + Status Dot
    auto* topRow = new QHBoxLayout();
    auto* titleLabel = new QLabel(m_label.toUpper(), this);
    titleLabel->setObjectName("KpiLabel");
    
    auto* dot = new QWidget(this);
    dot->setFixedSize(8, 8);
    dot->setStyleSheet(QString("background-color: %1; border-radius: 4px;").arg(m_accentColor.name()));

    topRow->addWidget(titleLabel);
    topRow->addStretch();
    topRow->addWidget(dot);
    layout->addLayout(topRow);

    // Value
    m_valueLabel = new QLabel(QString::number(m_value), this);
    m_valueLabel->setObjectName("KpiValue");
    // Color varies per card — we'll set it here or via QSS. 
    // The task says "color varies per card", so I'll set it here using accentColor.
    m_valueLabel->setStyleSheet(QString("color: %1;").arg(m_accentColor.name()));
    layout->addWidget(m_valueLabel);

    // Subtitle
    m_subtitleLabel = new QLabel(m_subtitle, this);
    m_subtitleLabel->setStyleSheet("font-size: 11px; color: #6B7068;");
    layout->addWidget(m_subtitleLabel);

    layout->addStretch();

    // Animation
    m_glowAnim = new QPropertyAnimation(this, "glowOpacity", this);
    m_glowAnim->setDuration(200);
    m_glowAnim->setEasingCurve(QEasingCurve::OutCubic);
}

void KpiCard::setValue(int value)
{
    m_value = value;
    m_valueLabel->setText(QString::number(m_value));
}

void KpiCard::setValueText(const QString& text)
{
    m_valueLabel->setText(text);
}

void KpiCard::setSubtitle(const QString& text)
{
    m_subtitle = text;
    m_subtitleLabel->setText(m_subtitle);
}

void KpiCard::enterEvent(QEnterEvent* event)
{
    m_hovered = true;
    setContentsMargins(16, 14, 16, 18); // Lift content 2px
    m_glowAnim->stop();
    m_glowAnim->setDuration(200);
    m_glowAnim->setStartValue(m_glowOpacity);
    m_glowAnim->setEndValue(1.0f);
    m_glowAnim->start();
    QFrame::enterEvent(event);
}

void KpiCard::leaveEvent(QEvent* event)
{
    m_hovered = false;
    setContentsMargins(16, 16, 16, 16); // Reset lift
    m_glowAnim->stop();
    m_glowAnim->setDuration(300);
    m_glowAnim->setStartValue(m_glowOpacity);
    m_glowAnim->setEndValue(0.0f);
    m_glowAnim->start();
    QFrame::leaveEvent(event);
}

void KpiCard::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    
    QRect cardRect = rect();
    if (m_hovered) {
        cardRect.adjust(0, -2, 0, -2);
    }

    // Base card background
    p.setBrush(QColor("#2A2E2A"));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(cardRect, 8, 8);

    // Gradient bloom
    if (m_glowOpacity > 0.0f) {
        QRadialGradient grad(cardRect.width() * 0.3, cardRect.y(), cardRect.width() * 0.9);
        QColor glowColor = m_accentColor;
        glowColor.setAlphaF(m_glowOpacity * 0.18f);
        grad.setColorAt(0, glowColor);
        grad.setColorAt(1, Qt::transparent);
        p.setBrush(grad);
        p.drawRoundedRect(cardRect, 8, 8);
    }

    // Border
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(m_hovered
        ? m_accentColor.lighter(120)
        : QColor("#3A3E3A"), 1));
    p.drawRoundedRect(cardRect.adjusted(0,0,-1,-1), 8, 8);
}