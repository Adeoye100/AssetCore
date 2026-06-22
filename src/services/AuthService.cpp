#include "AuthService.h"
#include "../core/Session.h"
#include <QCryptographicHash>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QString AuthService::hashPassword(const QString& password, const QString& email)
{
    const QByteArray data = (email.trimmed().toLower() + ":" + password).toUtf8();
    return QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex();
}

bool AuthService::login(const QString& email, const QString& password, UserSession& out)
{
    const QString hash = hashPassword(password, email);
    QSqlQuery q;
    q.prepare(
        "SELECT id, full_name, email, role, department, position "
        "FROM employees "
        "WHERE LOWER(TRIM(email)) = LOWER(TRIM(:e)) "
        "  AND password_hash = :h AND is_active = 1 LIMIT 1");
    q.bindValue(":e", email.trimmed());
    q.bindValue(":h", hash);
    if (!q.exec() || !q.next()) return false;
    out.id         = q.value(0).toInt();
    out.fullName   = q.value(1).toString();
    out.email      = q.value(2).toString();
    out.role       = q.value(3).toString();
    out.department = q.value(4).toString();
    out.position   = q.value(5).toString();
    Session::instance().set(out);
    return true;
}

void AuthService::logout()  { Session::instance().clear(); }

void AuthService::ensureDefaultAdmin()
{
    QSqlQuery chk;
    chk.exec("SELECT COUNT(*) FROM employees WHERE password_hash IS NOT NULL");
    if (chk.next() && chk.value(0).toInt() > 0) return;

    const QString email = "admin@company.com";
    const QString hash  = hashPassword("admin123", email);
    QSqlQuery ins;
    ins.prepare(
        "INSERT INTO employees "
        "  (full_name, email, department, position, password_hash, role, is_active, created_at)"
        " VALUES ('System Admin', :e, 'IT', 'Administrator', :h, 'admin', 1, datetime('now'))");
    ins.bindValue(":e", email);
    ins.bindValue(":h", hash);
    if (!ins.exec())
        qWarning() << "ensureDefaultAdmin failed:" << ins.lastError().text();
    else
        qDebug() << "Default admin seeded: admin@company.com / admin123";
}
