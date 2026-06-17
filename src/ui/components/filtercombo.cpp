// filtercombo.cpp
#include "filtercombo.h"
#include <QVBoxLayout>

FilterCombo::FilterCombo(const QString& label,
                         const QStringList& options,
                         QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    m_label = new QLabel(label, this);
    m_label->setStyleSheet(
        "color:#A8AEA8;font-size:11px;letter-spacing:0.05em;");

    m_combo = new QComboBox(this);
    m_combo->addItems(options);
    m_combo->setFixedHeight(34);
    m_combo->setCursor(Qt::PointingHandCursor);

    layout->addWidget(m_label);
    layout->addWidget(m_combo);

    connect(m_combo, &QComboBox::currentTextChanged,
            this, &FilterCombo::filterChanged);
}

QString FilterCombo::currentValue() const
{
    return m_combo->currentIndex() == 0 ? "" : m_combo->currentText();
}

void FilterCombo::reset()
{
    m_combo->setCurrentIndex(0);
}
