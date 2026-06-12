#pragma once
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QDebug>

class Database {
public:
    static Database& instance();
    bool open(const QString& path);
    bool runMigrations(const QString& sqlPath);
    QSqlDatabase& db() { return m_db; }
    bool isOpen() const { return m_db.isOpen(); }
    
    // Convenience: execute a prepared statement
    // QT_PORT note: mirrors better-sqlite3 db.prepare(SQL).get/run(params)
    QSqlQuery prepare(const QString& sql);
    
private:
    Database() = default;
    QSqlDatabase m_db;
};