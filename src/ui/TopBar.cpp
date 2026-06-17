#include "core/appsettings.h"

AppSettings& AppSettings::instance()
{
    static AppSettings inst;
    return inst;
}

AppSettings::AppSettings()
    : m_settings("YourCompany", "AssetCore")
{}

// ── Sidebar ──────────────────────────────────────────────────────────────────

bool AppSettings::sidebarCollapsed() const
{
    return m_settings.value("ui/sidebarCollapsed", false).toBool();
}

void AppSettings::setSidebarCollapsed(bool collapsed)
{
    m_settings.setValue("ui/sidebarCollapsed", collapsed);
}

// ── Last page ────────────────────────────────────────────────────────────────

int AppSettings::lastPageIndex() const
{
    return m_settings.value("ui/lastPageIndex", 0).toInt();
}

void AppSettings::setLastPageIndex(int index)
{
    m_settings.setValue("ui/lastPageIndex", index);
}

// ── Window geometry ──────────────────────────────────────────────────────────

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

// ── Database path ────────────────────────────────────────────────────────────

QString AppSettings::dbPath() const
{
    return m_settings.value("db/path", "").toString();
}

void AppSettings::setDbPath(const QString& path)
{
    m_settings.setValue("db/path", path);
}

// ── Theme ────────────────────────────────────────────────────────────────────

QString AppSettings::theme() const
{
    return m_settings.value("ui/theme", "dark").toString();
}

void AppSettings::setTheme(const QString& theme)
{
    m_settings.setValue("ui/theme", theme);
}