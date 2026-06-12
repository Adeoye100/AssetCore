#ifndef CATEGORYSERVICE_H
#define CATEGORYSERVICE_H

#include "../core/Types.h"
#include <QList>
#include <QString>
#include <optional>

/**
 * CategoryService — CRUD for asset categories.
 * Mirror of: server/src/routes/categories.ts
 * QT_PORT: All SQL strings map directly to queries.ts constants.
 */
class CategoryService
{
public:
    QList<Category> getAll();
    std::optional<Category> getById(int id);
    int    create(const Category& category);
    bool   update(const Category& category);
    bool   remove(int id);

    // Returns true if any asset references this category
    bool isInUse(int id);

private:
    static const QString SQL_GET_ALL;
    static const QString SQL_GET_BY_ID;
    static const QString SQL_INSERT;
    static const QString SQL_UPDATE;
    static const QString SQL_DELETE;
    static const QString SQL_IN_USE;

    Category rowToCategory(const QSqlQuery& q);
};

#endif // CATEGORYSERVICE_H