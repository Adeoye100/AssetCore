  ✏️   EmployeeService.cpp  →  EmployeeService.h  ➜  employeeservice.h
#include "employeeservice.h"
  ✏️   EmployeeService.cpp  →  Database.h  ➜  database.h
#include "../core/database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// ── SQL constants ─────────────────────────────────────────────────────────────

const QString EmployeeService::SQL_GET_ALL = R"(
    SELECT id, full_name, email, department, position, phone,
           is_active, created_at
    FROM employees
    ORDER BY full_name ASC
)";

const QString EmployeeService::SQL_GET_ACTIVE = R"(
    SELECT id, full_name, email, department, position, phone,
           is_active, created_at
    FROM employees
    WHERE is_active = 1
    ORDER BY full_name ASC
)";

const QString EmployeeService::SQL_GET_BY_ID = R"(
    SELECT id, full_name, email, department, position, phone,
           is_active, created_at
    FROM employees WHERE id = :id
)";

const QString EmployeeService::SQL_INSERT = R"(
    INSERT INTO employees
        (full_name, email, department, position, phone, is_active, created_at)
    VALUES
        (:full_name, :email, :department, :position, :phone, 1, datetime('now'))
)";

const QString EmployeeService::SQL_UPDATE = R"(
    UPDATE employees
    SET full_name = :full_name, email = :email,
        department = :department, position = :position,
        phone = :phone
    WHERE id = :id
)";

const QString EmployeeService::SQL_DEACTIVATE = R"(
    UPDATE employees SET is_active = 0 WHERE id = :id
)";

const QString EmployeeService::SQL_REACTIVATE = R"(
    UPDATE employees SET is_active = 1 WHERE id = :id
)";

// ── Implementations ───────────────────────────────────────────────────────────

QList<Employee> EmployeeService::getAll(bool activeOnly)
{
    auto q = Database::instance().prepare(activeOnly ? SQL_GET_ACTIVE : SQL_GET_ALL);
    if (!q.exec()) {
        qWarning() << "EmployeeService::getAll:" << q.lastError().text();
        return {};
    }
    QList<Employee> results;
    while (q.next()) results.append(rowToEmployee(q));
    return results;
}

QList<Employee> EmployeeService::getActiveForCombo()
{
    return getAll(true);
}

std::optional<Employee> EmployeeService::getById(int id)
{
    auto q = Database::instance().prepare(SQL_GET_BY_ID);
    q.bindValue(":id", id);
    if (!q.exec() || !q.next()) return std::nullopt;
    return rowToEmployee(q);
}

int EmployeeService::create(const Employee& emp)
{
    auto q = Database::instance().prepare(SQL_INSERT);
    q.bindValue(":full_name",  emp.full_name);
    q.bindValue(":email",      emp.email);
    q.bindValue(":department", emp.department);
    q.bindValue(":position",   emp.position);
    q.bindValue(":phone",      emp.phone);
    if (!q.exec()) {
        qWarning() << "EmployeeService::create:" << q.lastError().text();
        return -1;
    }
    return q.lastInsertId().toInt();
}

bool EmployeeService::update(const Employee& emp)
{
    auto q = Database::instance().prepare(SQL_UPDATE);
    q.bindValue(":full_name",  emp.full_name);
    q.bindValue(":email",      emp.email);
    q.bindValue(":department", emp.department);
    q.bindValue(":position",   emp.position);
    q.bindValue(":phone",      emp.phone);
    q.bindValue(":id",         emp.id);
    return q.exec();
}

bool EmployeeService::deactivate(int id)
{
    auto q = Database::instance().prepare(SQL_DEACTIVATE);
    q.bindValue(":id", id);
    return q.exec();
}

bool EmployeeService::reactivate(int id)
{
    auto q = Database::instance().prepare(SQL_REACTIVATE);
    q.bindValue(":id", id);
    return q.exec();
}

Employee EmployeeService::rowToEmployee(const QSqlQuery& q)
{
    Employee e;
    e.id         = q.value("id").toInt();
    e.full_name  = q.value("full_name").toString();
    e.email      = q.value("email").toString();
    e.department = q.value("department").toString();
    e.position   = q.value("position").toString();
    e.phone      = q.value("phone").toString();
    e.is_active  = q.value("is_active").toBool();
    e.created_at = q.value("created_at").toString();
    return e;
