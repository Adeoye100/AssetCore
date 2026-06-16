#include "CategoryService.h"
  ✏️   CategoryService.cpp  →  Database.h  ➜  database.h
#include "../core/database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// ── SQL constants ─────────────────────────────────────────────────────────────
// QT_PORT: mirrors server/src/db/queries.ts CATEGORY_* exports

const QString CategoryService::SQL_GET_ALL = R"(
    SELECT id, name, description, created_at
    FROM categories
    ORDER BY name ASC
)";

const QString CategoryService::SQL_GET_BY_ID = R"(
    SELECT id, name, description, created_at
    FROM categories WHERE id = :id
)";

const QString CategoryService::SQL_INSERT = R"(
    INSERT INTO categories (name, description, created_at)
    VALUES (:name, :description, datetime('now'))
)";

const QString CategoryService::SQL_UPDATE = R"(
    UPDATE categories
    SET name = :name, description = :description
    WHERE id = :id
)";

const QString CategoryService::SQL_DELETE = R"(
    DELETE FROM categories WHERE id = :id
)";

const QString CategoryService::SQL_IN_USE = R"(
    SELECT COUNT(*) FROM assets WHERE category_id = :id
)";

// ── Implementations ───────────────────────────────────────────────────────────

QList<Category> CategoryService::getAll()
{
    auto q = Database::instance().prepare(SQL_GET_ALL);
    if (!q.exec()) {
        qWarning() << "CategoryService::getAll:" << q.lastError().text();
        return {};
    }
    QList<Category> results;
    while (q.next()) results.append(rowToCategory(q));
    return results;
}

std::optional<Category> CategoryService::getById(int id)
{
    auto q = Database::instance().prepare(SQL_GET_BY_ID);
    q.bindValue(":id", id);
    if (!q.exec() || !q.next()) return std::nullopt;
    return rowToCategory(q);
}

int CategoryService::create(const Category& cat)
{
    auto q = Database::instance().prepare(SQL_INSERT);
    q.bindValue(":name",        cat.name);
    q.bindValue(":description", cat.description);
    if (!q.exec()) {
        qWarning() << "CategoryService::create:" << q.lastError().text();
        return -1;
    }
    return q.lastInsertId().toInt();
}

bool CategoryService::update(const Category& cat)
{
    auto q = Database::instance().prepare(SQL_UPDATE);
    q.bindValue(":name",        cat.name);
    q.bindValue(":description", cat.description);
    q.bindValue(":id",          cat.id);
    if (!q.exec()) {
        qWarning() << "CategoryService::update:" << q.lastError().text();
        return false;
    }
    return true;
}

bool CategoryService::remove(int id)
{
    if (isInUse(id)) {
        qWarning() << "CategoryService::remove: category" << id << "is in use";
        return false;
    }
    auto q = Database::instance().prepare(SQL_DELETE);
    q.bindValue(":id", id);
    return q.exec();
}

bool CategoryService::isInUse(int id)
{
    auto q = Database::instance().prepare(SQL_IN_USE);
    q.bindValue(":id", id);
    if (q.exec() && q.next())
        return q.value(0).toInt() > 0;
    return false;
}

Category CategoryService::rowToCategory(const QSqlQuery& q)
{
    Category c;
    c.id          = q.value("id").toInt();
    c.name        = q.value("name").toString();
    c.description = q.value("description").toString();
    c.created_at  = q.value("created_at").toString();
    return c;
