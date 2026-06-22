#pragma once
#include <QFrame>
#include <QLabel>
#include <QColor>
#include <QPropertyAnimation>
#include <QEnterEvent>

class KpiCard : public QFrame
{
    Q_OBJECT
    Q_PROPERTY(float glowOpacity READ glowOpacity WRITE setGlowOpacity)

public:
    explicit KpiCard(const QString& label, int value, const QString& subtitle,
                     const QColor& accentColor, QWidget* parent = nullptr);

    void setValue(int value);
    void setValueText(const QString& text);
    void setSubtitle(const QString& text);

    float glowOpacity() const { return m_glowOpacity; }
    void setGlowOpacity(float opacity) { m_glowOpacity = opacity; update(); }

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_label;
    int     m_value;
    QString m_subtitle;
    QColor  m_accentColor;

    QLabel* m_valueLabel;
    QLabel* m_subtitleLabel;
    
    bool m_hovered = false;
    float m_glowOpacity = 0.0f;
    QPropertyAnimation* m_glowAnim;
};