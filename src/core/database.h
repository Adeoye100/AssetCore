#include "Database.h"
#include <QFile>
#include <QTextStream>
#include <QDir>

Database& Database::instance() {
    static Database inst;
    return inst;
}

bool Database::open(const QString& path) {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);
    
    if (!m_db.open()) {
        qCritical() << "DB open failed:" << m_db.lastError().text();
        return false;
    }
    
    // Enable WAL mode + foreign keys — same as Node.js connection.ts
    QSqlQuery q(m_db);
    q.exec("PRAGMA journal_mode=WAL");
    q.exec("PRAGMA foreign_keys=ON");
    qInfo() << "Database opened:" << path;
    return true;
}

bool Database::runMigrations(const QString& sqlPath) {
    QFile file(sqlPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Migration file not found:" << sqlPath;
        return false;
    }
    QString sql = QTextStream(&file).readAll();
    // Split on statement boundaries and execute each
    const auto stmts = sql.split(";", Qt::SkipEmptyParts);
    QSqlQuery q(m_db);
    for (const auto& stmt : stmts) {
        const QString trimmed = stmt.trimmed();
        if (!trimmed.isEmpty() && !q.exec(trimmed)) {
            qWarning() << "Migration error:" << q.lastError().text();
        }
    }
    qInfo() << "Migrations applied from" << sqlPath;
    return true;
}

QSqlQuery Database::prepare(const QString& sql) {
    QSqlQuery q(m_db);
    q.prepare(sql);
    return q;
}