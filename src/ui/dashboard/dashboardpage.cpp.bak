#include "dashboardpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QEvent>
#include <QTableWidget>
#include <QHeaderView>
#include <QDebug>

DashboardPage::DashboardPage(QWidget* parent) : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    mainLayout->setSpacing(24);

    // Page Header
    auto* headerLbl = new QLabel("Dashboard Overview", this);
    headerLbl->setStyleSheet("color: #F5F5F5; font-size: 28px; font-weight: bold; letter-spacing: 1px;");
    mainLayout->addWidget(headerLbl);

    // KPI Grid Layout
    auto* kpiLayout = new QHBoxLayout();
    kpiLayout->setSpacing(20);

    // Create the 4 KPI Cards (Title, Label Ref, Color, Filter ID)
    kpiLayout->addWidget(createKpiCard("Total Assets", m_lblTotalAssets, "#4CAF50", "")); 
    kpiLayout->addWidget(createKpiCard("Active", m_lblActiveAssets, "#2196F3", "active"));      
    kpiLayout->addWidget(createKpiCard("Assigned", m_lblAssignedAssets, "#FFC107", "assigned"));  
    kpiLayout->addWidget(createKpiCard("In Maintenance", m_lblMaintenanceAssets, "#F44336", "maintenance")); 

    mainLayout->addLayout(kpiLayout);
    
    // Subheader for Activity
    auto* activityLbl = new QLabel("Recent Assignments", this);
    activityLbl->setStyleSheet("color: #E0E0E0; font-size: 18px; font-weight: 600; margin-top: 16px;");
    mainLayout->addWidget(activityLbl);

    // Initialize the Table
    setupRecentActivityTable();
    mainLayout->addWidget(m_recentTable);
}

QWidget* DashboardPage::createKpiCard(const QString& title, QLabel*& valueLabel, const QString& accentColor, const QString& filterId)
{
    auto* card = new QWidget(this);
    card->setObjectName(filterId); // Store the filter term in the object name
    
    card->setStyleSheet(QString(
        "QWidget { "
        "  background-color: rgba(30, 30, 30, 0.85); "
        "  border: 1px solid rgba(255, 255, 255, 0.08); "
        "  border-radius: 12px; "
        "  border-top: 2px solid %1; "
        "}"
        "QWidget:hover { "
        "  background-color: rgba(45, 45, 45, 0.95); "
        "  border: 1px solid rgba(255, 255, 255, 0.15); "
        "  border-top: 2px solid %1; "
        "}"
    ).arg(accentColor));

    card->setCursor(Qt::PointingHandCursor);
    card->installEventFilter(this); // Intercept clicks

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(8);

    auto* titleLbl = new QLabel(title, card);
    titleLbl->setStyleSheet("color: #A0A0A0; font-size: 14px; font-weight: 500; text-transform: uppercase; border: none; background: transparent;");
    
    valueLabel = new QLabel("-", card);
    valueLabel->setStyleSheet("color: #FFFFFF; font-size: 36px; font-weight: bold; border: none; background: transparent;");

    layout->addWidget(titleLbl);
    layout->addWidget(valueLabel);
    
    return card;
}

void DashboardPage::setupRecentActivityTable()
{
    m_recentTable = new QTableWidget(this);
    m_recentTable->setColumnCount(4);
    m_recentTable->setHorizontalHeaderLabels({"Asset Tag", "Device", "Assigned To", "Date"});
    m_recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_recentTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    
    // Premium transparent table styling
    m_recentTable->setStyleSheet(
        "QTableWidget { background-color: rgba(20, 20, 20, 0.6); border: 1px solid rgba(255, 255, 255, 0.05); border-radius: 8px; color: #E0E0E0; gridline-color: rgba(255,255,255,0.05); }"
        "QHeaderView::section { background-color: rgba(30, 30, 30, 0.9); color: #888888; font-weight: bold; padding: 8px; border: none; border-bottom: 1px solid rgba(255,255,255,0.05); }"
        "QTableWidget::item { padding: 8px; border-bottom: 1px solid rgba(255,255,255,0.02); }"
    );
    m_recentTable->setSelectionMode(QAbstractItemView::NoSelection);
    m_recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recentTable->setShowGrid(false);
    m_recentTable->verticalHeader()->setVisible(false);
}

bool DashboardPage::eventFilter(QObject* watched, QEvent* event)
{
    // Detect mouse clicks on our KPI cards
    if (event->type() == QEvent::MouseButtonPress) {
        QString filterId = watched->objectName();
        qDebug() << "KPI Clicked. Filtering by:" << filterId;
        emit kpiClicked(filterId);
        return true; 
    }
    return QWidget::eventFilter(watched, event);
}

void DashboardPage::refresh()
{
    qDebug() << "DashboardPage: Refreshing live data...";

    auto fetchCount = [](const QString& queryStr) -> QString {
        QSqlQuery q;
        if (q.exec(queryStr) && q.next()) return q.value(0).toString();
        return "0";
    };

    // 1. Update KPIs
    m_lblTotalAssets->setText(fetchCount("SELECT COUNT(*) FROM assets"));
    m_lblActiveAssets->setText(fetchCount("SELECT COUNT(*) FROM assets WHERE status = 'active'"));
    m_lblAssignedAssets->setText(fetchCount("SELECT COUNT(*) FROM assets WHERE status = 'assigned'"));
    m_lblMaintenanceAssets->setText(fetchCount("SELECT COUNT(*) FROM assets WHERE status = 'maintenance'"));

    // 2. Update Recent Activity Feed (Using a JOIN to get employee names)
    m_recentTable->setRowCount(0);
    QSqlQuery q;
    q.prepare(
        "SELECT a.asset_tag, a.name, e.full_name, a.updated_at "
        "FROM assets a "
        "LEFT JOIN assignments assign ON a.id = assign.asset_id "
        "LEFT JOIN employees e ON assign.employee_id = e.id "
        "WHERE a.status = 'assigned' "
        "ORDER BY a.updated_at DESC LIMIT 5"
    );
    
    if (q.exec()) {
        int row = 0;
        while (q.next()) {
            m_recentTable->insertRow(row);
            m_recentTable->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
            m_recentTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
            // If employee name is null (just in case), show "Unknown"
            QString assignee = q.value(2).isNull() ? "Unknown User" : q.value(2).toString();
            m_recentTable->setItem(row, 2, new QTableWidgetItem(assignee));
            
            // Format the date string cleanly
            QString dateStr = q.value(3).toString().split("T").first();
            m_recentTable->setItem(row, 3, new QTableWidgetItem(dateStr));
            row++;
        }
    } else {
        qWarning() << "Failed to fetch recent assignments:" << q.lastError().text();
    }
}
