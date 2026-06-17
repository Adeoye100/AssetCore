#include "maintenancemodel.h"

MaintenanceModel::MaintenanceModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int MaintenanceModel::rowCount(const QModelIndex&) const
{
    return m_data.size();
}

int MaintenanceModel::columnCount(const QModelIndex&) const
{
    return ColCount;
}

QVariant MaintenanceModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size()) return {};
    const MaintenanceLog& m = m_data.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColReportedDate: return m.reported_date;
        case ColIssue:        return m.issue_description;
        case ColStatus:       return m.status.toUpper();
        case ColTechnician:   return m.technician.isEmpty() ? "—" : m.technician;
        case ColCost:         return m.cost > 0
                       ? QString("$%1").arg(m.cost, 0, 'f', 2)
                       : "—";
        case ColResolvedDate: return m.resolved_date.isEmpty() ? "Pending" : m.resolved_date;
        }
    }

    if (role == Qt::ForegroundRole && index.column() == ColStatus) {
        return statusColor(m.status);
    }

    return {};
}

QVariant MaintenanceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) {
        return {};
    }

    static const QStringList headers = {
        "REPORTED DATE", "ISSUE", "STATUS",
        "TECHNICIAN", "COST", "RESOLVED DATE"
    };
    return headers.value(section);
}

void MaintenanceModel::refresh(int assetId, const QString& statusFilter)
{
    beginResetModel();
    m_data = m_service.getAll(assetId, statusFilter);
    endResetModel();
}

MaintenanceLog MaintenanceModel::logAt(int row) const
{
    return m_data.value(row);
}

QColor MaintenanceModel::statusColor(const QString& status) const
{
    if (status == "open")        return QColor("#E87070");
    if (status == "in_progress") return QColor("#E8C870");
    if (status == "resolved")    return QColor("#9FE870");
    return QColor("#A8AEA8");
}