#include "SearchDropdown.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QEvent>

SearchDropdown::SearchDropdown(QWidget* parent) : QFrame(parent)
{
    setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setStyleSheet(
        "QFrame {"
        "  background-color: #2A2C2A;"
        "  border: 1px solid #4A4C4A;"
        "  border-radius: 6px;"
        "}");
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(4, 4, 4, 4);
    m_layout->setSpacing(2);
    setFixedWidth(320);
    hide();
}

void SearchDropdown::clearRows()
{
    QLayoutItem* item;
    while ((item = m_layout->takeAt(0))) {
        delete item->widget();
        delete item;
    }
}

void SearchDropdown::addRow(const QString& text, const QString& category,
                           const QString& searchTerm, bool isRecent)
{
    auto* row = new QFrame(this);
    row->setCursor(Qt::PointingHandCursor);
    row->setStyleSheet(
        "QFrame { background: transparent; border-radius: 4px; }"
        "QFrame:hover { background: rgba(159,232,112,0.10); }");
    row->setFixedHeight(40);
    row->setProperty("searchTerm", searchTerm);

    auto* hl = new QHBoxLayout(row);
    hl->setContentsMargins(10, 0, 10, 0);
    hl->setSpacing(10);

    auto* icon = new QLabel(isRecent ? "~" : "?", row);
    icon->setFixedWidth(16);
    icon->setStyleSheet("color:#9A9C9A; font-size:13px; border:none; background:transparent;");

    auto* textLbl = new QLabel(text, row);
    textLbl->setStyleSheet("color:#F5F5F5; font-size:13px; border:none; background:transparent;");

    auto* badge = new QLabel(category, row);
    badge->setStyleSheet(
        "color:#9FE870; font-size:10px; letter-spacing:0.04em;"
        "border:none; background:transparent;");

    hl->addWidget(icon);
    hl->addWidget(textLbl, 1);
    hl->addWidget(badge);

    m_layout->addWidget(row);
    row->installEventFilter(this);
}

bool SearchDropdown::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        auto* row = qobject_cast<QFrame*>(watched);
        if (row) {
            QString term = row->property("searchTerm").toString();
            emit suggestionChosen(term);
            hideDropdown();
            return true;
        }
    }
    return QFrame::eventFilter(watched, event);
}

void SearchDropdown::showMatches(const QList<SearchMatch>& matches)
{
    clearRows();
    if (matches.isEmpty()) { hideDropdown(); return; }
    for (const auto& m : matches)
        addRow(m.text, m.category, m.searchTerm, false);
    adjustSize();
    show();
    raise();
}

void SearchDropdown::showRecent(const QStringList& recentSearches)
{
    clearRows();
    if (recentSearches.isEmpty()) { hideDropdown(); return; }
    for (const auto& term : recentSearches)
        addRow(term, "Recent", term, true);
    adjustSize();
    show();
    raise();
}

void SearchDropdown::hideDropdown() { hide(); }

void SearchDropdown::positionBelow(QWidget* anchor)
{
    if (!anchor) return;
    QPoint globalPos = anchor->mapToGlobal(QPoint(0, anchor->height() + 4));
    move(globalPos);
    setFixedWidth(anchor->width() > 280 ? anchor->width() : 320);
}
