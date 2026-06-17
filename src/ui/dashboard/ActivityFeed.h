#pragma once
#include <QWidget>
#include <QLabel>
#include <QScrollArea>
#include <QVBoxLayout>

struct ActivityEntry {
    QString action;
    QString timestamp;
    QString statusColor;
};

class ActivityFeed : public QWidget
{
    Q_OBJECT
public:
    explicit ActivityFeed(QWidget* parent = nullptr);

    void setEntries(const QList<ActivityEntry>& entries);
    void clearEntries();
    void addEntry(const ActivityEntry& entry);

private:
    static QString relativeTime(const QString& isoTimestamp);

    QScrollArea* m_scrollArea    = nullptr;
    QWidget*     m_feedContainer = nullptr;
    QVBoxLayout* m_feedLayout    = nullptr;
};