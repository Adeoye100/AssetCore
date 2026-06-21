#include "assetlistpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>

AssetListPage::AssetListPage(QWidget* parent) : QWidget(parent)
{
    setupUi();
}

// ── UI construction ───────────────────────────────────────────────────────────

void AssetListPage::setupUi()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(16);

    auto* headerLbl = new QLabel("Asset Inventory", this);
    headerLbl->setStyleSheet(
        "color:#F5F5F5; font-size:28px; font-weight:bold; letter-spacing:1px;");
    layout->addWidget(headerLbl);

    // ── Filter row ───────────────────────────────────────────────────────────
    auto* filterRow = new QHBoxLayout();
    filterRow->setSpacing(10);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search by name or asset tag...");
    m_searchEdit->setFixedHeight(36);
    m_searchEdit->setStyleSheet(
        "QLineEdit { background:#2A2C2A; color:#F5F5F5; border:1px solid #4A4C4A;"
        "border-radius:6px; padding:0 12px; font-size:13px; }"
        "QLineEdit:focus { border-color:#9FE870; }");

    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItem("All Status", "");
    m_statusCombo->addItem("Active",      "active");
    m_statusCombo->addItem("Assigned",    "assigned");
    m_statusCombo->addItem("Maintenance", "maintenance");
    m_statusCombo->addItem("Retired",     "retired");
    m_statusCombo->setFixedHeight(36);
    m_statusCombo->setMinimumWidth(150);
    m_statusCombo->setStyleSheet(
        "QComboBox { background:#2A2C2A; color:#F5F5F5; border:1px solid #4A4C4A;"
        "border-radius:6px; padding:0 10px; font-size:13px; }"
        "QComboBox:focus { border-color:#9FE870; }"
        "QComboBox::drop-down { border:none; width:24px; }"
        "QComboBox QAbstractItemView { background:#2A2C2A; color:#F5F5F5;"
        "selection-background-color:#1F4A00; selection-color:#9FE870; }");

    filterRow->addWidget(m_searchEdit, 1);
    filterRow->addWidget(m_statusCombo);
    layout->addLayout(filterRow);

    // ── Table ────────────────────────────────────────────────────────────────
    setupTable();
    layout->addWidget(m_tableView, 1);

    // ── Connections — filters re-apply automatically, no manual refresh needed
    connect(m_searchEdit, &QLineEdit::textChanged,
            this, &AssetListPage::onFiltersChanged);
    connect(m_statusCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AssetListPage::onFiltersChanged);

    refresh();
}

void AssetListPage::setupTable()
{
    m_model = new AssetTableModel(this);

    m_tableView = new QTableView(this);
    m_tableView->setModel(m_model);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->setShowGrid(false);
    m_tableView->verticalHeader()->setDefaultSectionSize(44);

    m_tableView->setStyleSheet(
        "QTableView { "
        "  background-color: rgba(20,20,20,0.6); "
        "  alternate-background-color: rgba(30,30,30,0.6); "
        "  border: 1px solid rgba(255,255,255,0.05); "
        "  border-radius: 8px; "
        "  color: #E0E0E0; "
        "  outline: none; "
        "}"
        "QHeaderView::section { "
        "  background-color: rgba(40,40,40,0.9); "
        "  color: #888888; "
        "  font-weight: bold; "
        "  font-size: 11px; "
        "  padding: 10px; "
        "  border: none; "
        "  border-bottom: 1px solid rgba(255,255,255,0.1); "
        "}"
        "QTableView::item { padding: 8px; }"
        "QTableView::item:selected { "
        "  background-color: rgba(159,232,112,0.18); color: #FFFFFF; "
        "}");
}

// ── Filtering ─────────────────────────────────────────────────────────────────

void AssetListPage::onFiltersChanged()
{
    applyCurrentFilters();
}

void AssetListPage::applyCurrentFilters()
{
    const QString status = m_statusCombo->currentData().toString();
    const QString search = m_searchEdit->text().trimmed();
    m_model->refresh(status, "", search);
}

// ── Public slots — kept for MainWindow / Dashboard KPI wiring ──────────────────

void AssetListPage::refresh()
{
    applyCurrentFilters();
}

void AssetListPage::filterByText(const QString& text)
{
    m_searchEdit->setText(text);   // triggers onFiltersChanged via signal
}

void AssetListPage::filterByStatus(const QString& status)
{
    int idx = m_statusCombo->findData(status);
    m_statusCombo->setCurrentIndex(idx >= 0 ? idx : 0);  // triggers onFiltersChanged
}
