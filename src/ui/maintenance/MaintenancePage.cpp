#include "MaintenancePage.h"
#include "../../services/maintenanceservice.h"
#include "../../ui/components/toastwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFont>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QDate>

MaintenancePage::MaintenancePage(QWidget* parent) : QWidget(parent)
{
    setupUi();
    setupConnections();
    m_model->refresh();
}

void MaintenancePage::setupUi()
{
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24, 24, 24, 24);
    vl->setSpacing(16);

    // ── Header ──
    auto* headerRow = new QHBoxLayout();
    auto* title = new QLabel("Maintenance", this);
    QFont tf("EB Garamond"); tf.setPointSize(22);
    title->setFont(tf);
    title->setStyleSheet("color:#F5F5F5;");

    m_logBtn = new QPushButton("  + Log Issue", this);
    m_logBtn->setObjectName("primaryBtn");
    m_logBtn->setCursor(Qt::PointingHandCursor);

    m_resolveBtn = new QPushButton("Mark Resolved", this);
    m_resolveBtn->setObjectName("ghostBtn");
    m_resolveBtn->setCursor(Qt::PointingHandCursor);
    m_resolveBtn->setEnabled(false);

    headerRow->addWidget(title);
    headerRow->addStretch();
    headerRow->addWidget(m_resolveBtn);
    headerRow->addWidget(m_logBtn);
    vl->addLayout(headerRow);

    // ── Status filter ──
    auto* filterRow = new QHBoxLayout();
    auto* filterLabel = new QLabel("Status:", this);
    filterLabel->setStyleSheet("color:#A8AEA8;");
    m_statusFilter = new QComboBox(this);
    m_statusFilter->addItems({"All", "open", "in_progress", "resolved"});
    m_statusFilter->setFixedHeight(34);
    filterRow->addWidget(filterLabel);
    filterRow->addWidget(m_statusFilter);
    filterRow->addStretch();
    vl->addLayout(filterRow);

    // ── Summary info bar ──
    auto* infoBar = new QFrame(this);
    infoBar->setObjectName("card");
    infoBar->setFixedHeight(48);
    auto* infoLayout = new QHBoxLayout(infoBar);
    infoLayout->setContentsMargins(16, 0, 16, 0);
    auto* infoLabel = new QLabel(
        "💡  Select a row and click 'Mark Resolved' to close an open issue "
        "and return the asset to Active status.", infoBar);
    infoLabel->setStyleSheet("color:#A8AEA8; font-size:12px;");
    infoLayout->addWidget(infoLabel);
    vl->addWidget(infoBar);

    // ── Table ──
    m_model = new MaintenanceModel(this);
    m_table = new QTableView(this);
    m_table->setModel(m_model);
    m_table->setObjectName("assetTable");
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->setDefaultSectionSize(48);
    m_table->setCursor(Qt::PointingHandCursor);
    vl->addWidget(m_table);
}

void MaintenancePage::setupConnections()
{
    connect(m_logBtn, &QPushButton::clicked,
            this, &MaintenancePage::onLogMaintenance);
    connect(m_resolveBtn, &QPushButton::clicked,
            this, &MaintenancePage::onResolve);
    connect(m_table->selectionModel(),
            &QItemSelectionModel::selectionChanged,
            this, &MaintenancePage::onSelectionChanged);
    connect(m_statusFilter, &QComboBox::currentTextChanged,
            this, [this](const QString& val) {
                m_model->refresh(-1, val == "All" ? "" : val);
            });
}

void MaintenancePage::onLogMaintenance()
{
    // Quick-entry dialog — in a full build this becomes MaintenanceLogDialog
    bool ok;
    QString issue = QInputDialog::getText(this, "Log Maintenance Issue",
                                          "Briefly describe the issue:", QLineEdit::Normal, "", &ok);
    if (!ok || issue.trimmed().isEmpty()) return;

    // Asset selection
    AssetService assetSvc;
    QStringList assetNames;
    QList<int> assetIds;
    for (const auto& a : assetSvc.getAll()) {
        assetNames << QString("[%1] %2").arg(a.asset_tag, a.name);
        assetIds << a.id;
    }
    int idx = 0;
    QString chosen = QInputDialog::getItem(this, "Select Asset",
                                           "Which asset needs maintenance?", assetNames, 0, false, &ok);
    if (!ok) return;
    idx = assetNames.indexOf(chosen);
    if (idx < 0) return;

    MaintenanceLog log;
    log.asset_id          = assetIds[idx];
    log.reported_date     = QDate::currentDate().toString("yyyy-MM-dd");
    log.issue_description = issue.trimmed();
    log.status            = "open";

    MaintenanceService svc;
    int newId = svc.create(log);
    if (newId > 0) {
        ToastWidget::show(window(), "Maintenance issue logged.", ToastWidget::Warning);
        refresh();
    } else {
        ToastWidget::show(window(), "Failed to log issue.", ToastWidget::Error);
    }
}

void MaintenancePage::onResolve()
{
    int id = selectedLogId();
    if (id < 0) return;

    bool ok;
    QString technician = QInputDialog::getText(this, "Resolve Issue",
                                               "Technician name:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    MaintenanceService svc;
    if (svc.resolve(id, QDate::currentDate().toString("yyyy-MM-dd"),
                    0.0, technician)) {
        ToastWidget::show(window(), "Issue resolved. Asset returned to Active.",
                          ToastWidget::Success);
        refresh();
    } else {
        ToastWidget::show(window(), "Resolution failed.", ToastWidget::Error);
    }
}

void MaintenancePage::onSelectionChanged()
{
    int id = selectedLogId();
    if (id < 0) { m_resolveBtn->setEnabled(false); return; }
    MaintenanceService svc;
    auto log = svc.getById(id);
    m_resolveBtn->setEnabled(log.has_value() && log->status != "resolved");
}

int MaintenancePage::selectedLogId() const
{
    auto rows = m_table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return -1;
    return m_model->logAt(rows.first().row()).id;
}

void MaintenancePage::refresh()
{
    QString status = m_statusFilter->currentText();
    m_model->refresh(-1, status == "All" ? "" : status);
    m_resolveBtn->setEnabled(false);
}