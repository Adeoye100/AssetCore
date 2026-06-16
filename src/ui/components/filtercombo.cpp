  ✏️   filtercombo.cpp  →  FilterCombo.h  ➜  filtercombo.h
#include "filtercombo.h"

FilterCombo::FilterCombo(const QString& allLabel,
                         const QStringList& options,
                         QWidget* parent)
    : QComboBox(parent), m_allLabel(allLabel)
{
    setObjectName("filterCombo");
    setFixedHeight(36);
    setCursor(Qt::PointingHandCursor);

    // "All X" is always index 0 and maps to empty filter
    addItem(allLabel);
    for (const auto& opt : options)
        addItem(opt);

    setStyleSheet(
        "QComboBox#filterCombo {"
        "  background-color: #2A342A;"
        "  color: #F5F5F5;"
        "  border: 1px solid rgba(159,232,112,0.2);"
        "  border-radius: 4px;"
        "  padding: 0 10px;"
        "  font-size: 13px;"
        "  min-width: 140px;"
        "}"
        "QComboBox#filterCombo:focus {"
        "  border-color: #9FE870;"
        "}"
        "QComboBox#filterCombo::drop-down {"
        "  border: none;"
        "  width: 24px;"
        "}"
        "QComboBox#filterCombo::down-arrow {"
        "  image: url(:/icons/chevron-down.svg);"
        "  width: 14px; height: 14px;"
        "}"
        "QComboBox#filterCombo QAbstractItemView {"
        "  background-color: #1E2620;"
        "  color: #F5F5F5;"
        "  border: 1px solid rgba(159,232,112,0.2);"
        "  selection-background-color: rgba(159,232,112,0.12);"
        "  selection-color: #9FE870;"
        "  outline: none;"
        "}"
        );
}

QString FilterCombo::activeFilter() const
{
    // Index 0 is always the "All" label → return empty string
    if (currentIndex() == 0)
        return QString();
    return currentText();
}

void FilterCombo::resetToAll()
{
    setCurrentIndex(0);
