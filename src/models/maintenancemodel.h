#ifndef MAINTENANCEMODEL_H
#define MAINTENANCEMODEL_H

#include <QAbstractTableModel>
#include "../core/Types.h"
#include "../services/MaintenanceService.h"

/**
 * MaintenanceModel — QAbstractTableModel for maintenance logs.
 * Used in MaintenancePage (all open logs) and
 * AssetDetailPage (logs for a specific asset).
 *
 * Mirror of: TanStack Query useMaintenance hook +
 *            MaintenanceTable React component.
 */
class MaintenanceModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Column {
        ColDate = 0,
        ColIssue,
        ColTechnician,
        ColCost,
        ColStatus,
        ColResolvedDate,
        ColCount
    };

    explicit MaintenanceModel(QObject* parent = nullptr);

    int      rowCount   (const QModelIndex& parent = {}) const override;
    int      columnCount(const QModelIndex& parent = {}) const override;
    QVariant data       (const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData (int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void refreshAll();
    void refreshForAsset(int assetId);
    void refreshOpen();

    MaintenanceLog logAt(int row) const;

private:
    QList<MaintenanceLog> m_data;
    MaintenanceService    m_service;

    static QColor statusColor(const QString& status);
};

#endif // MAINTENANCEMODEL_H