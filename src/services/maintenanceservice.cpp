#include "maintenanceservice.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

QList<MaintenanceLog> MaintenanceService::getAll(int assetId, const QString& statusFilter)
{
    QList<MaintenanceLog> list;

    QString queryStr = "SELECT id, asset_id, description, cost, maintenance_date, status FROM maintenance_logs";
    QStringList conditions;

    if (assetId != -1) {
        conditions.append("asset_id = :assetId");
    }
    if (!statusFilter.isEmpty() && statusFilter != "All") {
        conditions.append("status = :status");
    }

    if (!conditions.isEmpty()) {
        queryStr += " WHERE " + conditions.join(" AND ");
    }

    QSqlQuery query;
    query.prepare(queryStr);

    if (assetId != -1) {
        query.bindValue(":assetId", assetId);
    }
    if (!statusFilter.isEmpty() && statusFilter != "All") {
        query.bindValue(":status", statusFilter);
    }

    if (!query.exec()) {
        qDebug() << "Failed to fetch maintenance logs:" << query.lastError().text();
        return list;
    }

    while (query.next()) {
        MaintenanceLog log;
        log.id = query.value("id").toInt();
        log.asset_id = query.value("asset_id").toInt();
        log.issue_description = query.value("description").toString();
        log.cost = query.value("cost").toDouble();
        log.reported_date = query.value("maintenance_date").toString(); // Matches model expectation
        log.status = query.value("status").toString();
        list.append(log);
    }

    return list;
}