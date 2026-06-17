// #pragma once
// #include <QSqlQuery>
// #include <optional>
// #include <QSqlQuery>
// #include <optional>
// #include <QList>
// #include <QString>
// #include "../core/Types.h"

// class MaintenanceService
// {
// public:
//     MaintenanceService() = default;

//     // Fetch all maintenance logs (newest first)
//     QList<MaintenanceLog> MaintenanceService::getAll(int assetId, const QString& statusFilter)
//     {
//         QList<MaintenanceLog> list;

//         QString queryStr = "SELECT id, asset_id, description, cost, maintenance_date, status FROM maintenance_logs";
//         QStringList conditions;

//         if (assetId != -1) {
//             conditions.append("asset_id = :assetId");
//         }
//         if (!statusFilter.isEmpty() && statusFilter != "All") {
//             conditions.append("status = :status");
//         }

//         if (!conditions.isEmpty()) {
//             queryStr += " WHERE " + conditions.join(" AND ");
//         }

//         QSqlQuery query;
//         query.prepare(queryStr);

//         if (assetId != -1) {
//             query.bindValue(":assetId", assetId);
//         }
//         if (!statusFilter.isEmpty() && statusFilter != "All") {
//             query.bindValue(":status", statusFilter);
//         }

//         if (!query.exec()) {
//             qDebug() << "Failed to fetch maintenance logs:" << query.lastError().text();
//             return list;
//         }

//         while (query.next()) {
//             MaintenanceLog log;
//             log.id = query.value("id").toInt();
//             log.assetId = query.value("asset_id").toInt();
//             log.description = query.value("description").toString();
//             log.cost = query.value("cost").toDouble();
//             log.date = query.value("maintenance_date").toDate();
//             log.status = query.value("status").toString();
//             list.append(log);
//         }

//         return list;
//     }

//     // Fetch logs for a specific asset
//     QList<MaintenanceLog> getByAssetId(int assetId);

//     // Fetch only open / in_progress logs
//     QList<MaintenanceLog> getOpen();

//     // Single record
//     std::optional<MaintenanceLog> getById(int id);

//     // CRUD
//     int  create(const MaintenanceLog& log);
//     bool update(const MaintenanceLog& log);
//     bool remove(int id);

// private:
//     MaintenanceLog rowToLog(const QSqlQuery& q) const;

//     static const QString SQL_GET_ALL;
//     static const QString SQL_GET_BY_ASSET;
//     static const QString SQL_GET_OPEN;
//     static const QString SQL_GET_BY_ID;
//     static const QString SQL_INSERT;
//     static const QString SQL_UPDATE;
//     static const QString SQL_DELETE;
// };


#pragma once
#include <QList>
#include <QString>
#include "../core/Types.h"

class MaintenanceService
{
public:
    QList<MaintenanceLog> getAll(int assetId = -1, const QString& statusFilter = QString());
};