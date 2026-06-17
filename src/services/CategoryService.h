#pragma once
// CategoryService.h -- CRUD for asset categories
#include "../core/Types.h"
#include <QList>
#include <QStringList>
#include <optional>

class CategoryService
{
public:
    QList<Category>         getAll();
    std::optional<Category> getById(int id);
    int    create(const Category& cat);
    bool   update(const Category& cat);
    bool   remove(int id);
    QStringList getAllNames();

private:
    Category rowToCategory(const QSqlQuery& q);
};