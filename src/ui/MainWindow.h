#pragma once
// forward declaration — full include in .cpp
class SettingsPage;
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
    void onKpiClicked(const QString& filterId);
    void onProfileClicked();

private:
    TopBar*          m_topBar;
    SettingsPage*    m_settingsPage  = nullptr;
    Sidebar*         m_sidebar;
    QStackedWidget*  m_stack;
    DashboardPage*   m_dashboardPage;
    AssetListPage*   m_assetListPage;
    AssignmentPage*  m_assignmentPage;
    MaintenancePage* m_maintenancePage;
    ReportsPage*     m_reportsPage;
    void setupConnections();
};
