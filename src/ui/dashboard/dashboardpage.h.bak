#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>

class QLabel;
class QVBoxLayout;
class QHBoxLayout;
class QTableWidget;

class DashboardPage : public QWidget
{
    Q_OBJECT
public:
    explicit DashboardPage(QWidget* parent = nullptr);
    void refresh();

signals:
    // Signal to tell MainWindow to jump to the Asset page and filter
    void kpiClicked(const QString& filterText);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QWidget* createKpiCard(const QString& title, QLabel*& valueLabel, const QString& accentColor, const QString& filterId);
    void setupRecentActivityTable();

    QLabel* m_lblTotalAssets;
    QLabel* m_lblActiveAssets;
    QLabel* m_lblAssignedAssets;
    QLabel* m_lblMaintenanceAssets;
    
    QTableWidget* m_recentTable;
};

#endif // DASHBOARDPAGE_H
