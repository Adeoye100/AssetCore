#pragma once
#include <QList>
#include <QString>
#include <QSqlQuery>
#include <optional>
#include "../core/Types.h"

class CategoryService
{
public:
    CategoryService() = default;

    QList<Category>         getAll();
    std::optional<Category> getById(int id);
    int                     create(const Category& cat);
    bool                    update(const Category& cat);
    bool                    remove(int id);
    bool                    isInUse(int id);

private:
    Category rowToCategory(const QSqlQuery& q);

    static const QString SQL_GET_ALL;
    static const QString SQL_GET_BY_ID;
    static const QString SQL_INSERT;
    static const QString SQL_UPDATE;
    static const QString SQL_DELETE;
    static const QString SQL_IN_USE;
};
