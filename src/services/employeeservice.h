#ifndef EMPLOYEESERVICE_H
#define EMPLOYEESERVICE_H

#include "../core/Types.h"
#include <QList>
#include <QString>
#include <optional>

/**
 * EmployeeService — CRUD for employees.
 * Mirror of: server/src/routes/employees.ts
 * Soft-delete sets is_active = 0 (mirrors web backend).
 */
class EmployeeService
{
public:
    QList<Employee> getAll(bool activeOnly = true);
    std::optional<Employee> getById(int id);
    int  create(const Employee& employee);
    bool update(const Employee& employee);
    bool deactivate(int id);   // soft delete: is_active = 0
    bool reactivate(int id);

    // For combobox population in AssignDialog
    QList<Employee> getActiveForCombo();

private:
    static const QString SQL_GET_ALL;
    static const QString SQL_GET_ACTIVE;
    static const QString SQL_GET_BY_ID;
    static const QString SQL_INSERT;
    static const QString SQL_UPDATE;
    static const QString SQL_DEACTIVATE;
    static const QString SQL_REACTIVATE;

    Employee rowToEmployee(const QSqlQuery& q);
};

#endif // EMPLOYEESERVICE_H