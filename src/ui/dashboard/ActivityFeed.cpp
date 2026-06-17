#include "ActivityFeed.h"
#include <QHBoxLayout>
#include <QFrame>
#include <QDateTime>
#include <QFont>
#include <QPainter>

ActivityFeed::ActivityFeed(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("activityFeed");

    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    auto* titleRow = new QHBoxLayout();
    auto* title = new QLabel("Recent Activity");
    QFont tf("EB Garamond"); tf.setPointSize(14);
    title->setFont(tf);
    title->setStyleSheet("color: #F5F5F5;");
    titleRow->addWidget(title);
    titleRow->addStretch();
    outerLayout->addLayout(titleRow);
    outerLayout->addSpacing(12);

    m_feedContainer = new QWidget();
    m_feedContainer->setObjectName("feedContainer");
    m_feedContainer->setStyleSheet("background: transparent;");
    m_feedLayout = new QVBoxLayout(m_feedContainer);
    m_feedLayout->setContentsMargins(0, 0, 0, 0);
    m_feedLayout->setSpacing(0);
    m_feedLayout->addStretch();

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidget(m_feedContainer);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setStyleSheet("background: transparent;");

    outerLayout->addWidget(m_scrollArea, 1);
}

void ActivityFeed::setEntries(const QList<ActivityEntry>& entries)
{
    clearEntries();
    for (const auto& entry : entries)
        addEntry(entry);
    m_feedLayout->addStretch();
}

void ActivityFeed::clearEntries()
{
    QLayoutItem* item;
    while ((item = m_feedLayout->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
}

void ActivityFeed::addEntry(const ActivityEntry& entry)
{
    auto* row = new QWidget(m_feedContainer);
    row->setFixedHeight(52);
    row->setStyleSheet(
        "QWidget { border-bottom: 1px solid rgba(255,255,255,0.05); }"
        "QWidget:hover { background-color: rgba(159,232,112,0.04); }"
        );

    auto* hl = new QHBoxLayout(row);
    hl->setContentsMargins(0, 0, 0, 0);
    hl->setSpacing(12);

    auto* dot = new QLabel(row);
    dot->setFixedSize(8, 8);
    dot->setStyleSheet(QString(
                           "QLabel {"
                           "  background-color: %1;"
                           "  border-radius: 4px;"
                           "}"
                           ).arg(entry.statusColor.isEmpty()
                                    ? "#9FE870" : entry.statusColor));

    auto* actionLabel = new QLabel(entry.action, row);
    actionLabel->setStyleSheet("color: #F5F5F5; font-size: 13px;");
    actionLabel->setWordWrap(false);
    actionLabel->setMaximumWidth(320);

    const QString display = entry.timestamp.contains('T')
                                ? relativeTime(entry.timestamp)
                                : entry.timestamp;
    auto* tsLabel = new QLabel(display, row);
    tsLabel->setStyleSheet("color: #A8AEA8; font-size: 11px;");
    tsLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    hl->addWidget(dot, 0, Qt::AlignVCenter);
    hl->addWidget(actionLabel, 1);
    hl->addWidget(tsLabel);

    const int stretchIdx = m_feedLayout->count() > 0
                               ? m_feedLayout->count() - 1 : 0;
    m_feedLayout->insertWidget(stretchIdx, row);
}

QString ActivityFeed::relativeTime(const QString& isoTimestamp)
{
    const QDateTime dt  = QDateTime::fromString(isoTimestamp, Qt::ISODate);
    const QDateTime now = QDateTime::currentDateTime();
    if (!dt.isValid()) return isoTimestamp;

    const qint64 secs = dt.secsTo(now);
    if (secs < 60)        return "Just now";
    if (secs < 3600)      return QString("%1 min ago").arg(secs / 60);
    if (secs < 86400)     return QString("%1 hr ago").arg(secs / 3600);
    if (secs < 86400 * 7) return QString("%1 days ago").arg(secs / 86400);
    return dt.toString("d MMM yyyy");
}