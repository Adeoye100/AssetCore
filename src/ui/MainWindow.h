#pragma once
// MainWindow.h -- AssetCore main application window
// FORWARD DECLARATIONS ONLY. No page headers.
// All page #includes live in MainWindow.cpp exclusively.
#include <QMainWindow>
#include <QStackedWidget>

class TopBar;
class Sidebar;
class DashboardPage;
class AssetListPage;
class AssignmentPage;
class MaintenancePage;
class ReportsPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onPageChanged(int index);
    void onSearchChanged(const QString& text);

private:
    TopBar*          m_topBar;
    Sidebar*         m_sidebar;
    QStackedWidget*  m_stack;
    DashboardPage*   m_dashboardPage;
    AssetListPage*   m_assetListPage;
    AssignmentPage*  m_assignmentPage;
    MaintenancePage* m_maintenancePage;
    ReportsPage*     m_reportsPage;

    void setupConnections();
};
