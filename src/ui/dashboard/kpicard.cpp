  ✏️   kpicard.cpp  →  KpiCard.h  ➜  kpicard.h
#include "kpicard.h"
#include <QPainter>
#include <QFont>

KpiCard::KpiCard(const QString& label, int value,
                 const QIcon& icon, QWidget* parent)
    : QWidget(parent), m_label(label), m_value(value), m_icon(icon) {}

void KpiCard::setValue(int value) {
    m_value = value;
    update();  // triggers repaint
}

void KpiCard::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRect r = rect();
    
    // ── Card background ──
    p.setBrush(QColor("#1E2620"));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(r.adjusted(0,1,0,0), 6, 6);
    
    // ── Accent top border (1px, #9FE870 at 30% opacity) ──
    p.setPen(QPen(QColor(159, 232, 112, 77), 1));
    p.drawLine(12, 0, r.width() - 12, 0);
    
    // ── Card border ──
    p.setPen(QPen(QColor(159, 232, 112, 38), 1));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r.adjusted(0,1,-1,-1), 6, 6);
    
    // ── Icon (top-right, 20px) ──
    const QPixmap px = m_icon.pixmap(20, 20);
    p.setOpacity(0.7);
    p.drawPixmap(r.width() - 36, 20, px);
    p.setOpacity(1.0);
    
    // ── Value (EB Garamond, 36px) ──
    QFont numFont("EB Garamond");
    numFont.setPointSize(28);
    p.setFont(numFont);
    p.setPen(QColor("#F5F5F5"));
    p.drawText(QRect(20, 18, r.width()-56, 50),
               Qt::AlignLeft | Qt::AlignVCenter,
               QString::number(m_value));
    
    // ── Label (Helvetica, 11px uppercase) ──
    QFont labelFont("Helvetica Neue", 9);
    labelFont.setLetterSpacing(QFont::AbsoluteSpacing, 1.2);
    p.setFont(labelFont);
    p.setPen(QColor("#A8AEA8"));
    p.drawText(QRect(20, 65, r.width()-40, 30),
               Qt::AlignLeft | Qt::AlignVCenter,
               m_label.toUpper());
