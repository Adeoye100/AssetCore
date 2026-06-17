#pragma once
// assettablemodel.h -- QAbstractTableModel for asset list
#include <QAbstractTableModel>
#include <QColor>
#include "../core/Types.h"
#include "../services/AssetService.h"

class AssetTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum Column {
        ColTag = 0, ColName, ColCategory, ColStatus,
        ColLocation, ColAssignedTo, ColPurchaseDate, ColCount
    };

    explicit AssetTableModel(QObject* parent = nullptr);

    int      rowCount(const QModelIndex& parent = {}) const override;
    int      columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index,
                  int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void  refresh(const QString& status   = "",
                  const QString& category = "",
                  const QString& search   = "");
    Asset assetAt(int row) const;

private:
    QList<Asset>  m_data;
    AssetService  m_service;
    QColor        statusColor(const Asset& a) const;
};
