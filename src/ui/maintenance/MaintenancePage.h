#pragma once
#include <QWidget>
#include <QTableView>
#include <QSqlQueryModel>
#include <QHBoxLayout>
#include "../dashboard/KpiCard.h"

class MaintenancePage : public QWidget {
    Q_OBJECT
public:
    explicit MaintenancePage(QWidget* parent = nullptr);
    void refresh();

private slots:
    void onLogMaintenance();

private:
    void setupUi();
    
    KpiCard* m_openCard;
    KpiCard* m_progressCard;
    KpiCard* m_completedCard;
    
    QTableView* m_view;
    QSqlQueryModel* m_model;
    QHBoxLayout* m_kpiLayout;
};
