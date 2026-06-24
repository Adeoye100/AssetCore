#include "MaintenancePage.h"
#include "MaintenanceLogDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

MaintenancePage::MaintenancePage(QWidget* parent) : QWidget(parent)
{
    setupUi();
    refresh();
}

void MaintenancePage::setupUi()
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 28, 32, 28);
    mainLayout->setSpacing(24);

    // Header
    auto* header = new QHBoxLayout();
    auto* title = new QLabel(tr("Maintenance"), this);
    title->setObjectName("PageTitle");
    
    auto* logBtn = new QPushButton(tr("+ LOG MAINTENANCE"), this);
    logBtn->setObjectName("PrimaryButton");
    connect(logBtn, &QPushButton::clicked, this, &MaintenancePage::onLogMaintenance);

    header->addWidget(title);
    header->addStretch();
    header->addWidget(logBtn);
    mainLayout->addLayout(header);

    // KPI Row
    auto* kpiWidget = new QWidget(this);
    m_kpiLayout = new QHBoxLayout(kpiWidget);
    m_kpiLayout->setContentsMargins(0, 0, 0, 0);
    m_kpiLayout->setSpacing(16);

    m_openCard = new KpiCard(tr("OPEN ITEMS"), 0, tr("Awaiting action"), QColor("#E8A030"), this);
    m_progressCard = new KpiCard(tr("IN PROGRESS"), 0, tr("Under repair"), QColor("#4A90D9"), this);
    m_completedCard = new KpiCard(tr("COMPLETED"), 0, tr("Last 30 days"), QColor("#9FE870"), this);

    m_kpiLayout->addWidget(m_openCard);
    m_kpiLayout->addWidget(m_progressCard);
    m_kpiLayout->addWidget(m_completedCard);
    m_kpiLayout->addStretch();
    mainLayout->addWidget(kpiWidget);

    // Table
    m_view = new QTableView(this);
    m_view->setAlternatingRowColors(true);
    m_view->setShowGrid(false);
    m_model = new QSqlQueryModel(this);
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->verticalHeader()->setVisible(false);
    m_view->horizontalHeader()->setStretchLastSection(true);
    
    mainLayout->addWidget(m_view, 1);
}

void MaintenancePage::refresh()
{
    // Update KPI cards
    QSqlQuery q;
    if (q.exec("SELECT "
               "SUM(CASE WHEN status='open' THEN 1 ELSE 0 END), "
               "SUM(CASE WHEN status='in_progress' THEN 1 ELSE 0 END), "
               "SUM(CASE WHEN status='completed' THEN 1 ELSE 0 END) "
               "FROM maintenance_logs")) {
        if (q.next()) {
            m_openCard->setValue(q.value(0).toInt());
            m_progressCard->setValue(q.value(1).toInt());
            m_completedCard->setValue(q.value(2).toInt());
        }
    }

    // Update Table
    m_model->setQuery(R"(
        SELECT
          a.asset_tag || ' — ' || a.name AS asset,
          ml.issue_description AS description,
          ml.reported_date AS scheduled_date,
          ml.status,
          ml.cost
        FROM maintenance_logs ml
        JOIN assets a ON a.id = ml.asset_id
        ORDER BY ml.reported_date DESC
    )");

    m_model->setHeaderData(0, Qt::Horizontal, tr("ASSET"));
    m_model->setHeaderData(1, Qt::Horizontal, tr("DESCRIPTION"));
    m_model->setHeaderData(2, Qt::Horizontal, tr("DATE"));
    m_model->setHeaderData(3, Qt::Horizontal, tr("STATUS"));
    m_model->setHeaderData(4, Qt::Horizontal, tr("COST"));
}

void MaintenancePage::onLogMaintenance()
{
    MaintenanceLogDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        refresh();
    }
}
