#pragma once
#include <QAbstractTableModel>
#include "../core/Types.h"
#include "../services/AssetService.h"

class AssetTableModel : public QAbstractTableModel {
    Q_OBJECT
    
public:
    enum Column {
        ColTag = 0, ColName, ColCategory, ColAssignedTo,
        ColLocation, ColStatus, ColPurchaseDate, ColCount
    };
    
    explicit AssetTableModel(QObject* parent = nullptr);
    
    // Required QAbstractTableModel overrides
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    
    // Data management
    void refresh(const QString& status = "",
                 const QString& category = "",
                 const QString& search = "");
    Asset assetAt(int row) const;
    int assetIdAt(int row) const;
    
private:
    QList<Asset> m_assets;
    AssetService m_service;
};