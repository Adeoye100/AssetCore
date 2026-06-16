#include "ReportsPage.h"
  ✏️   ReportsPage.cpp  →  ToastWidget.h  ➜  toastwidget.h
#include "../../ui/components/toastwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QFileDialog>
#include <QStandardItemModel>
#include <QFrame>
#include <QFont>
#include <QLocale>

ReportsPage::ReportsPage(QWidget* parent)
    : QWidget(parent)
{
    setupUi();
}

void ReportsPage::setupUi()
{
    setObjectName("reportsPage");
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24, 24, 24, 24);
    vl->setSpacing(16);

    // ── Page title ────────────────────────────────────────────────────────────
    QFont tf("EB Garamond"); tf.setPointSize(20);
    auto* title = new QLabel("Reports");
    title->setFont(tf);
    title->setStyleSheet("color: #F5F5F5;");

    auto* sub = new QLabel("Generate and export asset reports.");
    sub->setStyleSheet("color: #A8AEA8; font-size: 13px;");
    vl->addWidget(title);
    vl->addWidget(sub);

    // ── Filter panel ──────────────────────────────────────────────────────────
    auto* filterFrame = new QFrame();
    filterFrame->setObjectName("card");
    filterFrame->setStyleSheet(
        "QFrame#card { background: #1E2620; border-radius: 6px;"
        "  border: 1px solid rgba(159,232,112,0.15); padding: 4px; }");
    auto* fl = new QHBoxLayout(filterFrame);
    fl->setContentsMargins(16, 12, 16, 12);
    fl->setSpacing(12);

    m_statusFilter   = new FilterCombo("All Status",
                                     {"active", "assigned", "maintenance", "retired"});
    m_categoryFilter = new FilterCombo("All Categories",
                                       {"Electronics", "Furniture", "Vehicles", "Software", "Other"});
    m_deptFilter     = new FilterCombo("All Departments",
                                   {"IT", "Finance", "Operations", "HR", "Logistics"});

    m_dateFrom = new QDateEdit(QDate(QDate::currentDate().year(), 1, 1));
    m_dateFrom->setCalendarPopup(true);
    m_dateFrom->setDisplayFormat("dd/MM/yyyy");
    m_dateFrom->setFixedHeight(36);
    m_dateFrom->setStyleSheet(
        "background:#2A342A;color:#F5F5F5;border:1px solid rgba(159,232,112,0.2);"
        "border-radius:4px;padding:0 8px;");

    m_dateTo = new QDateEdit(QDate::currentDate());
    m_dateTo->setCalendarPopup(true);
    m_dateTo->setDisplayFormat("dd/MM/yyyy");
    m_dateTo->setFixedHeight(36);
    m_dateTo->setStyleSheet(m_dateFrom->styleSheet());

    auto* fromLabel = new QLabel("From:");
    fromLabel->setStyleSheet("color:#A8AEA8;font-size:12px;");
    auto* toLabel = new QLabel("To:");
    toLabel->setStyleSheet("color:#A8AEA8;font-size:12px;");

    auto* applyBtn = new QPushButton("Apply Filters");
    applyBtn->setObjectName("primaryBtn");
    applyBtn->setFixedHeight(36);
    applyBtn->setCursor(Qt::PointingHandCursor);

    auto* clearLink = new QPushButton("Clear");
    clearLink->setFlat(true);
    clearLink->setStyleSheet("color:#9FE870;font-size:12px;background:transparent;border:none;");
    clearLink->setCursor(Qt::PointingHandCursor);

    fl->addWidget(m_statusFilter);
    fl->addWidget(m_categoryFilter);
    fl->addWidget(m_deptFilter);
    fl->addWidget(fromLabel);
    fl->addWidget(m_dateFrom);
    fl->addWidget(toLabel);
    fl->addWidget(m_dateTo);
    fl->addWidget(applyBtn);
    fl->addWidget(clearLink);
    vl->addWidget(filterFrame);

    // ── Summary stats bar ─────────────────────────────────────────────────────
    auto* statsFrame = new QFrame();
    statsFrame->setStyleSheet(
        "background-color: #163300; border-radius: 6px;");
    statsFrame->setFixedHeight(72);
    auto* sl = new QHBoxLayout(statsFrame);
    sl->setContentsMargins(24, 0, 24, 0);
    sl->setSpacing(0);

    auto addStat = [&](const QString& label, QLabel*& valOut) {
        sl->addWidget(makeStat(label, valOut));
        if (label != "Maintenance Cost (YTD)") {  // not last
            auto* sep = new QFrame();
            sep->setFixedWidth(1);
            sep->setFixedHeight(40);
            sep->setStyleSheet("background: rgba(255,255,255,0.1);");
            sl->addWidget(sep);
        }
    };

    addStat("Total Value",           m_statValue);
    addStat("Active Assets",         m_statTotal);
    addStat("Avg Asset Age",         m_statAge);
    addStat("Maintenance Cost (YTD)",m_statMaintCost);
    vl->addWidget(statsFrame);

    // ── Results table ─────────────────────────────────────────────────────────
    m_table = new QTableView(this);
    m_table->setObjectName("assetTable");
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->setDefaultSectionSize(46);
    m_table->setSortingEnabled(true);
    vl->addWidget(m_table, 1);

    // ── Export row ────────────────────────────────────────────────────────────
    auto* exportRow = new QHBoxLayout();
    exportRow->addStretch();

    auto* csvBtn = new QPushButton("  Export CSV");
    csvBtn->setObjectName("ghostBtn");
    csvBtn->setFixedHeight(34);
    csvBtn->setIcon(QIcon(":/icons/download.svg"));
    csvBtn->setIconSize({16,16});
    csvBtn->setCursor(Qt::PointingHandCursor);

    exportRow->addWidget(csvBtn);
    vl->addLayout(exportRow);

    // Connections
    connect(applyBtn,  &QPushButton::clicked, this, &ReportsPage::onApplyFilters);
    connect(clearLink, &QPushButton::clicked, this, &ReportsPage::onClearFilters);
    connect(csvBtn,    &QPushButton::clicked, this, &ReportsPage::onExportCsv);

    refresh();
}

// ── Data loading ──────────────────────────────────────────────────────────────

void ReportsPage::refresh()
{
    runReport();
    updateSummaryStats();
}

void ReportsPage::runReport()
{
    ReportFilter f;
    f.status     = m_statusFilter->activeFilter();
    f.category   = m_categoryFilter->activeFilter();
    f.department = m_deptFilter->activeFilter();
    f.dateFrom   = m_dateFrom->date().toString(Qt::ISODate);
    f.dateTo     = m_dateTo->date().toString(Qt::ISODate);

    m_currentAssets = m_reportService.getFilteredAssets(f);

    // Build a QStandardItemModel from the asset list
    auto* model = new QStandardItemModel(m_currentAssets.size(), 8, this);
    model->setHorizontalHeaderLabels({
        "ASSET TAG", "NAME", "CATEGORY", "STATUS",
        "ASSIGNED TO", "LOCATION", "PURCHASE DATE", "PRICE (₦)"
    });

    for (int row = 0; row < m_currentAssets.size(); ++row) {
        const Asset& a = m_currentAssets[row];
        const QList<QString> cells = {
            a.asset_tag,
            a.name,
            a.category_name,
            statusToString(a.status).toUpper(),
            a.assigned_to_name.isEmpty() ? "—" : a.assigned_to_name,
            a.location,
            a.purchase_date,
            QLocale().toString(a.purchase_price, 'f', 2)
        };
        for (int col = 0; col < cells.size(); ++col) {
            auto* item = new QStandardItem(cells[col]);
            item->setForeground(QColor("#F5F5F5"));
            if (col == 3) { // Status
                const QString s = statusToString(a.status);
                if (s == "active")
                    item->setForeground(QColor("#9FE870"));
                else if (s == "maintenance")
                    item->setForeground(QColor("#E8C870"));
                else if (s == "retired")
                    item->setForeground(QColor("#A8AEA8"));
            }
            model->setItem(row, col, item);
        }
    }

    // Swap model (old model auto-deleted as child of table)
    if (auto* old = m_table->model()) old->deleteLater();
    m_table->setModel(model);
}

void ReportsPage::updateSummaryStats()
{
    const double totalVal  = m_reportService.getTotalValue({});
    const auto   summary   = m_reportService.getSummary();
    const double avgAge    = m_reportService.getAverageAgeYears();
    const double maintCost = m_reportService.getMaintenanceCostYtd();

    m_statValue->setText(
        QString("₦%1").arg(QLocale().toString(totalVal, 'f', 0)));
    m_statTotal->setText(QString::number(summary.active));
    m_statAge->setText(QString("%1 yrs").arg(avgAge, 0, 'f', 1));
    m_statMaintCost->setText(
        QString("₦%1").arg(QLocale().toString(maintCost, 'f', 0)));
}

// ── Slots ─────────────────────────────────────────────────────────────────────

void ReportsPage::onApplyFilters() { runReport(); }

void ReportsPage::onClearFilters()
{
    m_statusFilter->resetToAll();
    m_categoryFilter->resetToAll();
    m_deptFilter->resetToAll();
    m_dateFrom->setDate(QDate(QDate::currentDate().year(), 1, 1));
    m_dateTo->setDate(QDate::currentDate());
    runReport();
}

void ReportsPage::onExportCsv()
{
    if (m_currentAssets.isEmpty()) {
        ToastWidget::show(parentWidget(),
                          "No data to export. Apply filters first.", ToastWidget::Warning);
        return;
    }
    const QString path = QFileDialog::getSaveFileName(
        this, "Export CSV", "AssetCore_Report.csv",
        "CSV Files (*.csv)");
    if (path.isEmpty()) return;

    if (m_reportService.exportToCsv(m_currentAssets, path)) {
        ToastWidget::show(parentWidget(),
                          QString("Exported %1 rows to CSV.").arg(m_currentAssets.size()));
    } else {
        ToastWidget::show(parentWidget(),
                          "Export failed. Check file permissions.", ToastWidget::Error);
    }
}

// ── Static helpers ────────────────────────────────────────────────────────────

QWidget* ReportsPage::makeStat(const QString& label, QLabel*& valueOut)
{
    auto* w  = new QWidget();
    auto* vl = new QVBoxLayout(w);
    vl->setContentsMargins(24, 0, 24, 0);
    vl->setAlignment(Qt::AlignCenter);

    valueOut = new QLabel("—");
    QFont vf("EB Garamond"); vf.setPointSize(16);
    valueOut->setFont(vf);
    valueOut->setStyleSheet("color: #F5F5F5;");
    valueOut->setAlignment(Qt::AlignCenter);

    auto* lbl = new QLabel(label.toUpper());
    lbl->setStyleSheet(
        "color: #A8AEA8; font-size: 10px; letter-spacing: 0.06em;");
    lbl->setAlignment(Qt::AlignCenter);

    vl->addWidget(valueOut);
    vl->addWidget(lbl);
    return w;
