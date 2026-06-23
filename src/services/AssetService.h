#pragma once
#include <QSqlQuery>
#include "../core/Types.h"
#include <QList>
#include <QString>
#include <optional>

class AssetService
{
public:
    // QT_PORT: mirrors GET /api/v1/assets
    QList<Asset> getAll(const QString& statusFilter = "",
                        const QString& categoryFilter = "",
                        const QString& search = "");

    // QT_PORT: mirrors GET /api/v1/assets/:id
    std::optional<Asset> getById(int id);

    // QT_PORT: mirrors POST /api/v1/assets
    int create(const Asset& asset);

    // QT_PORT: mirrors PUT /api/v1/assets/:id
    bool update(const Asset& asset);

    // QT_PORT: mirrors DELETE /api/v1/assets/:id (soft delete)
    bool retire(int id);
    bool remove(int id);  // hard delete — clears assignments/maintenance first

    // QT_PORT: mirrors automatic status transition on assignment
    bool updateStatus(int id, AssetStatus status);

    DashboardSummary getSummary();

    // Search suggestions across assets/categories/employees
    struct Suggestion { QString text; QString category; };
    QList<Suggestion> searchSuggestions(const QString& term, int limit = 8);

    QString lastError() const { return m_lastError; }

private:
    mutable QString m_lastError;
    static const QString SQL_GET_ALL;
    static const QString SQL_GET_BY_ID;
    static const QString SQL_INSERT;
    static const QString SQL_UPDATE;
    static const QString SQL_UPDATE_STATUS;
    static const QString SQL_SUMMARY;

    Asset rowToAsset(const QSqlQuery& q);
};
