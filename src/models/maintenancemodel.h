#ifndef MAINTENANCEMODEL_H
#define MAINTENANCEMODEL_H
// maintenancemodel.h -- AssetCore QAbstractTableModel for maintenance logs
#include <QAbstractTableModel>
#include "../core/Types.h"
#include "../services/maintenanceservice.h"

class MaintenanceModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum Column {
        ColReportedDate = 0, ColIssue, ColStatus,
        ColTechnician, ColCost, ColResolvedDate, ColCount
    };

    explicit MaintenanceModel(QObject* parent = nullptr);

    int      rowCount(const QModelIndex& parent = {}) const override;
    int      columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void           refresh(int assetId = -1, const QString& statusFilter = "");
    MaintenanceLog logAt(int row) const;

private:
    QList<MaintenanceLog> m_data;
    MaintenanceService    m_service;
};

#endif // MAINTENANCEMODEL_H
