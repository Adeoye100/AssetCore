#pragma once
// ============================================================
//  MaintenancePage.h — Maintenance logs table + actions
// ============================================================
#include <QWidget>
#include <QTableView>
#include <QComboBox>
#include <QPushButton>
#include "../../models/maintenancemodel.h"

class MaintenancePage : public QWidget
{
    Q_OBJECT
public:
    explicit MaintenancePage(QWidget* parent = nullptr);
    void refresh();

private slots:
    void onLogMaintenance();
    void onResolve();
    void onSelectionChanged();

private:
    QTableView*       m_table;
    MaintenanceModel* m_model;
    QComboBox*        m_statusFilter;
    QPushButton*      m_logBtn;
    QPushButton*      m_resolveBtn;

    void setupUi();
    void setupConnections();
    int  selectedLogId() const;
};