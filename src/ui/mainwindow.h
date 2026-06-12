#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "Sidebar.h"
#include "TopBar.h"
#include "dashboard/DashboardPage.h"
#include "assets/AssetListPage.h"
#include "assets/AssetDetailPage.h"
#include "assignments/AssignmentPage.h"
#include "maintenance/MaintenancePage.h"
#include "reports/ReportsPage.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    
private slots:
    void onNavChanged(int pageIndex);
    void onAssetSelected(int assetId);
    void onBackToList();
    
private:
    Sidebar*         m_sidebar;
    TopBar*          m_topBar;
    QStackedWidget*  m_stack;
    DashboardPage*   m_dashboard;
    AssetListPage*   m_assetList;
    AssetDetailPage* m_assetDetail;
    AssignmentPage*  m_assignments;
    MaintenancePage* m_maintenance;
    ReportsPage*     m_reports;
    
    void setupLayout();
    void setupConnections();
    void applyStyleSheet();
};