  ✏️   assettablemodel.cpp  →  AssetTableModel.h  ➜  assettablemodel.h
#include "assettablemodel.h"
#include <QColor>
#include <QFont>

AssetTableModel::AssetTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int AssetTableModel::rowCount(const QModelIndex&) const {
    return m_assets.size();
}
int AssetTableModel::columnCount(const QModelIndex&) const {
    return ColCount;
}

QVariant AssetTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_assets.size())
        return {};
    
    const Asset& a = m_assets.at(index.row());
    
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColTag:          return a.asset_tag;
        case ColName:         return a.name;
        case ColCategory:     return a.category_name;
        case ColAssignedTo:   return a.assigned_to_name.isEmpty()
                       ? "—" : a.assigned_to_name;
        case ColLocation:     return a.location;
        case ColStatus:       return statusToString(a.status).toUpper();
        case ColPurchaseDate: return a.purchase_date;
        }
    }
    
    if (role == Qt::ForegroundRole && index.column() == ColStatus) {
        switch (a.status) {
        case AssetStatus::Active:      return QColor("#9FE870");
        case AssetStatus::Assigned:    return QColor("#9FE870");
        case AssetStatus::Maintenance: return QColor("#E8C870");
        case AssetStatus::Retired:     return QColor("#A8AEA8");
        }
    }
    
    if (role == Qt::FontRole && index.column() == ColStatus) {
        QFont f; f.setPointSize(9); f.setLetterSpacing(QFont::AbsoluteSpacing, 1.0);
        return f;
    }
    
    return {};
}

QVariant AssetTableModel::headerData(int section,
                                     Qt::Orientation orientation, int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return {};
    static const QStringList headers = {
        "ASSET TAG", "NAME", "CATEGORY", "ASSIGNED TO",
        "LOCATION", "STATUS", "PURCHASE DATE"
    };
    return headers.value(section);
}

void AssetTableModel::refresh(const QString& status,
                              const QString& category,
                              const QString& search) {
    beginResetModel();
    m_assets = m_service.getAll(status, category, search);
    endResetModel();
}

Asset AssetTableModel::assetAt(int row) const {
    return m_assets.value(row);
}
int AssetTableModel::assetIdAt(int row) const {
    return m_assets.value(row).id;
