#include "core/AppSettings.h"

AppSettings& AppSettings::instance()
{
    static AppSettings inst;
    return inst;
}

AppSettings::AppSettings()
    : m_settings("YourCompany", "AssetCore")
{}

// ---------------- UI ----------------

bool AppSettings::sidebarCollapsed() const
{
    return m_settings.value("ui/sidebarCollapsed", false).toBool();
}

void AppSettings::setSidebarCollapsed(bool collapsed)
{
    m_settings.setValue("ui/sidebarCollapsed", collapsed);
}

int AppSettings::lastPageIndex() const
{
    return m_settings.value("ui/lastPageIndex", 0).toInt();
}

void AppSettings::setLastPageIndex(int index)
{
    m_settings.setValue("ui/lastPageIndex", index);
}

QByteArray AppSettings::windowGeometry() const
{
    return m_settings.value("ui/windowGeometry").toByteArray();
}

void AppSettings::setWindowGeometry(const QByteArray& geometry)
{
    m_settings.setValue("ui/windowGeometry", geometry);
}

QByteArray AppSettings::windowState() const
{
    return m_settings.value("ui/windowState").toByteArray();
}

void AppSettings::setWindowState(const QByteArray& state)
{
    m_settings.setValue("ui/windowState", state);
}

// ---------------- DB ----------------

QString AppSettings::dbPath() const
{
    return m_settings.value("db/path", "").toString();
}

void AppSettings::setDbPath(const QString& path)
{
    m_settings.setValue("db/path", path);
}

// ---------------- Theme ----------------

QString AppSettings::theme() const
{
    return m_settings.value("ui/theme", "dark").toString();
}

void AppSettings::setTheme(const QString& theme)
{
    m_settings.setValue("ui/theme", theme);
}
QStringList AppSettings::recentSearches() const
{
    return m_settings.value("search/recent").toStringList();
}

void AppSettings::addRecentSearch(const QString& term)
{
    if (term.trimmed().isEmpty()) return;
    QStringList list = recentSearches();
    list.removeAll(term);
    list.prepend(term);
    while (list.size() > 8) list.removeLast();
    m_settings.setValue("search/recent", list);
    m_settings.sync();
}

// ── Profile ──────────────────────────────────────────────────
QString AppSettings::profileFirstName() const
{ return m_settings.value("profile/firstName", "").toString(); }
void AppSettings::setProfileFirstName(const QString& v)
{ m_settings.setValue("profile/firstName", v); m_settings.sync(); }

QString AppSettings::profileLastName() const
{ return m_settings.value("profile/lastName", "").toString(); }
void AppSettings::setProfileLastName(const QString& v)
{ m_settings.setValue("profile/lastName", v); m_settings.sync(); }

QString AppSettings::profileEmail() const
{ return m_settings.value("profile/email", "").toString(); }
void AppSettings::setProfileEmail(const QString& v)
{ m_settings.setValue("profile/email", v); m_settings.sync(); }

// ── Notifications ─────────────────────────────────────────────
bool AppSettings::notifyMaintenance() const
{ return m_settings.value("notify/maintenance", true).toBool(); }
void AppSettings::setNotifyMaintenance(bool v)
{ m_settings.setValue("notify/maintenance", v); m_settings.sync(); }

bool AppSettings::notifyAssignment() const
{ return m_settings.value("notify/assignment", true).toBool(); }
void AppSettings::setNotifyAssignment(bool v)
{ m_settings.setValue("notify/assignment", v); m_settings.sync(); }

bool AppSettings::notifyReports() const
{ return m_settings.value("notify/reports", false).toBool(); }
void AppSettings::setNotifyReports(bool v)
{ m_settings.setValue("notify/reports", v); m_settings.sync(); }
