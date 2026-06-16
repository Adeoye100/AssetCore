  ✏️   maintenancemodel.cpp  →  MaintenanceModel.h  ➜  maintenancemodel.h
#include "maintenancemodel.h"
#include <QColor>
#include <QLocale>

MaintenanceModel::MaintenanceModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int MaintenanceModel::rowCount(const QModelIndex&) const { return m_data.size(); }
int MaintenanceModel::columnCount(const QModelIndex&) const { return ColCount; }

QVariant MaintenanceModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size())
        return {};

    const MaintenanceLog& m = m_data.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColDate:         return m.reported_date;
        case ColIssue:        return m.issue_description;
        case ColTechnician:   return m.technician.isEmpty() ? "—" : m.technician;
        case ColCost:         return m.cost > 0
                       ? QLocale(QLocale::English).toCurrencyString(m.cost, "₦")
                       : "—";
        case ColStatus:       return m.status.toUpper();
        case ColResolvedDate: return m.resolved_date.isEmpty() ? "—" : m.resolved_date;
        }
    }

    if (role == Qt::ForegroundRole && index.column() == ColStatus) {
        return statusColor(m.status);
    }

    return {};
}

QVariant MaintenanceModel::headerData(int section,
                                      Qt::Orientation orientation,
                                      int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return {};

    static const QStringList headers = {
        "DATE REPORTED", "ISSUE", "TECHNICIAN",
        "COST", "STATUS", "RESOLVED DATE"
    };
    return headers.value(section);
}

void MaintenanceModel::refreshAll()
{
    beginResetModel();
    m_data = m_service.getAll();
    endResetModel();
}

void MaintenanceModel::refreshForAsset(int assetId)
{
    beginResetModel();
    m_data = m_service.getByAssetId(assetId);
    endResetModel();
}

void MaintenanceModel::refreshOpen()
{
    beginResetModel();
    m_data = m_service.getOpen();
    endResetModel();
}

MaintenanceLog MaintenanceModel::logAt(int row) const
{
    return m_data.value(row);
}

QColor MaintenanceModel::statusColor(const QString& status)
{
    if (status == "open")        return QColor("#E87070");
    if (status == "in_progress") return QColor("#E8C870");
    if (status == "resolved")    return QColor("#9FE870");
    return QColor("#A8AEA8");
