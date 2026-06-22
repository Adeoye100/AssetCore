#include "database.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>
#include <QDir>
#include <QFileInfo>

Database& Database::instance()
{
    static Database inst;
    return inst;
}

bool Database::open(const QString& path)
{
    QDir().mkpath(QFileInfo(path).absolutePath());
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);
    if (!m_db.open()) {
        qCritical() << "Database::open failed:" << m_db.lastError().text();
        return false;
    }
    QSqlQuery pragma(m_db);
    pragma.exec("PRAGMA journal_mode=WAL;");
    pragma.exec("PRAGMA foreign_keys=ON;");
    return initSchema();
}

void Database::close()
{
    if (m_db.isOpen()) m_db.close();
}

bool Database::isOpen() const
{
    return m_db.isOpen();
}

QSqlQuery Database::prepare(const QString& sql) const
{
    QSqlQuery q(m_db);
    if (!q.prepare(sql))
        qWarning() << "Database::prepare failed:" << q.lastError().text()
                   << "SQL:" << sql;
    return q;
}

bool Database::initSchema()
{
    QSqlQuery q(m_db);
    const QStringList tables = {
        R"(CREATE TABLE IF NOT EXISTS assets (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            asset_tag TEXT NOT NULL UNIQUE, name TEXT NOT NULL,
            description TEXT, category_id INTEGER,
            purchase_date TEXT, purchase_price REAL DEFAULT 0,
            vendor TEXT, warranty_expiry TEXT,
            status TEXT DEFAULT 'active', location TEXT,
            image_path TEXT, notes TEXT,
            created_at TEXT, updated_at TEXT,
            FOREIGN KEY (category_id) REFERENCES categories(id)))",
        R"(CREATE TABLE IF NOT EXISTS categories (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE, description TEXT, created_at TEXT))",
        R"(CREATE TABLE IF NOT EXISTS employees (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            full_name TEXT NOT NULL, email TEXT, department TEXT,
            position TEXT, phone TEXT, is_active INTEGER DEFAULT 1,
            created_at TEXT))",
        R"(CREATE TABLE IF NOT EXISTS assignments (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            asset_id INTEGER NOT NULL, employee_id INTEGER NOT NULL,
            assigned_date TEXT, returned_date TEXT,
            assigned_by TEXT, notes TEXT, created_at TEXT,
            FOREIGN KEY (asset_id) REFERENCES assets(id),
            FOREIGN KEY (employee_id) REFERENCES employees(id)))",
        R"(CREATE TABLE IF NOT EXISTS maintenance_logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            asset_id INTEGER NOT NULL, reported_date TEXT,
            resolved_date TEXT, issue_description TEXT,
            cost REAL DEFAULT 0, technician TEXT,
            status TEXT DEFAULT 'open', notes TEXT, created_at TEXT,
            FOREIGN KEY (asset_id) REFERENCES assets(id)))"
    };
    for (const QString& sql : tables) {
        if (!q.exec(sql)) {
            qWarning() << "Schema error:" << q.lastError().text();
            return false;
        }
    }
    
    // Migration: add auth columns to employees if not present
    const QStringList migrations = {
        "ALTER TABLE employees ADD COLUMN password_hash TEXT",
        "ALTER TABLE employees ADD COLUMN role TEXT DEFAULT 'viewer'"
    };
    for (const QString& m : migrations) {
        QSqlQuery mq(m_db);
        mq.exec(m); // safe to ignore: fails silently when column already exists
    }

    qDebug() << "Schema initialised.";
    return true;
}
