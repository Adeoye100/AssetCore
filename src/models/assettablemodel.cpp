// assettablemodel.cpp
#include "assettablemodel.h"

AssetTableModel::AssetTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int AssetTableModel::rowCount(const QModelIndex&) const
    { return m_data.size(); }

int AssetTableModel::columnCount(const QModelIndex&) const
    { return ColCount; }

QVariant AssetTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size()) return {};
    const Asset& a = m_data.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case ColTag:         return a.asset_tag;
            case ColName:        return a.name;
            case ColCategory:    return a.category_name;
            case ColStatus:      return statusToString(a.status).toUpper();
            case ColLocation:    return a.location.isEmpty() ? "—" : a.location;
            case ColAssignedTo:  return a.assigned_to_name.isEmpty()
                                     ? "Unassigned" : a.assigned_to_name;
            case ColPurchaseDate:return a.purchase_date;
        }
    }
    if (role == Qt::ForegroundRole && index.column() == ColStatus)
        return statusColor(a);

    return {};
}

QVariant AssetTableModel::headerData(int section,
    Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return {};
    static const QStringList h = {
        "TAG","NAME","CATEGORY","STATUS",
        "LOCATION","ASSIGNED TO","PURCHASE DATE"
    };
    return h.value(section);
}

void AssetTableModel::refresh(const QString& status,
                               const QString& category,
                               const QString& search)
{
    beginResetModel();
    m_data = m_service.getAll(status, category, search);
    endResetModel();
}

Asset AssetTableModel::assetAt(int row) const
    { return m_data.value(row); }

QColor AssetTableModel::statusColor(const Asset& a) const
{
    switch (a.status) {
        case AssetStatus::Active:      return QColor("#9FE870");
        case AssetStatus::Assigned:    return QColor("#70B8E8");
        case AssetStatus::Maintenance: return QColor("#E8C870");
        case AssetStatus::Retired:     return QColor("#A8AEA8");
    }
    return QColor("#F5F5F5");
}
