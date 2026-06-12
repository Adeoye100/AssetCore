#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QSettings>
#include <QString>

/**
 * AppSettings — QSettings wrapper singleton.
 * Stores user preferences that persist across sessions.
 * Mirror: No web equivalent — this is desktop-only state.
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

private:
    AppSettings();
    QSettings m_settings;
};

#endif // APPSETTINGS_H