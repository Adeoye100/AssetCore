#pragma once

#include <QSettings>
#include <QString>
#include <QStringList>

/**
 * Stores user preferences that persist across sessions.
 */
class AppSettings
{
public:
    static AppSettings& instance();

    // Sidebar
    bool sidebarCollapsed() const;
    void setSidebarCollapsed(bool collapsed);

    // Last used page index
    int  lastPageIndex() const;
    void setLastPageIndex(int index);

    // Window geometry
    QByteArray windowGeometry() const;
    void       setWindowGeometry(const QByteArray& geometry);

    QByteArray windowState() const;
    void       setWindowState(const QByteArray& state);

    // Database path override (optional)
    QString dbPath() const;
    void    setDbPath(const QString& path);

    // Theme (reserved for future use)
    QString theme() const;
    void    setTheme(const QString& theme);

    // Recent searches -- max 8, most recent first
    QStringList recentSearches() const;
    void        addRecentSearch(const QString& term);

    // Profile
    QString profileFirstName() const;
    void    setProfileFirstName(const QString& v);
    QString profileLastName() const;
    void    setProfileLastName(const QString& v);
    QString profileEmail() const;
    void    setProfileEmail(const QString& v);

    // Notifications
    bool notifyMaintenance() const;
    void setNotifyMaintenance(bool v);
    bool notifyAssignment() const;
    void setNotifyAssignment(bool v);
    bool notifyReports() const;
    void setNotifyReports(bool v);

private:
    AppSettings();
    QSettings m_settings;
};
