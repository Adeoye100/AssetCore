#include "assetlistpage.h"
#include "assetformdialog.h"
#include "../components/toastwidget.h"
#include "../../services/AssetService.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>

AssetListPage::AssetListPage(QWidget* parent) : QWidget(parent)
{
    setupUi();
}

// -- UI construction --------------------------------------------------------

void AssetListPage::setupUi()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(16);

    // -- Header row: title + Add/Edit/Delete buttons --
    auto* headerRow = new QHBoxLayout();
    auto* headerLbl = new QLabel("Asset Inventory", this);
    headerLbl->setStyleSheet(
        "color:#F5F5F5; font-size:28px; font-weight:bold; letter-spacing:1px;");

    m_editBtn = new QPushButton("Edit", this);
    m_editBtn->setCursor(Qt::PointingHandCursor);
    m_editBtn->setEnabled(false);
    m_editBtn->setFixedHeight(36);
    m_editBtn->setStyleSheet(
        "QPushButton { background:transparent; color:#9FE870;"
        "  border:1px solid #5A8A40; border-radius:6px; padding:0 16px;"
        "  font-size:13px; font-weight:600; }"
        "QPushButton:disabled { color:#5A5C5A; border-color:#3A3C3A; }"
        "QPushButton:hover:!disabled { background:rgba(159,232,112,0.10); }");

    m_deleteBtn = new QPushButton("Delete", this);
    m_deleteBtn->setCursor(Qt::PointingHandCursor);
    m_deleteBtn->setEnabled(false);
    m_deleteBtn->setFixedHeight(36);
    m_deleteBtn->setStyleSheet(
        "QPushButton { background:transparent; color:#E89090;"
        "  border:1px solid #8A4040; border-radius:6px; padding:0 16px;"
        "  font-size:13px; font-weight:600; }"
        "QPushButton:disabled { color:#5A5C5A; border-color:#3A3C3A; }"
        "QPushButton:hover:!disabled { background:rgba(232,144,144,0.10); }");

    m_addBtn = new QPushButton("+ Add Asset", this);
    m_addBtn->setCursor(Qt::PointingHandCursor);
    m_addBtn->setFixedHeight(36);
    m_addBtn->setStyleSheet(
        "QPushButton { background:#9FE870; color:#0D1A08;"
        "  border:none; border-radius:6px; padding:0 18px;"
        "  font-size:13px; font-weight:700; }"
        "QPushButton:hover { background:#B5F58C; }");

    headerRow->addWidget(headerLbl);
    headerRow->addStretch();
    headerRow->addWidget(m_editBtn);
    headerRow->addWidget(m_deleteBtn);
    headerRow->addWidget(m_addBtn);
    layout->addLayout(headerRow);

    // -- Filter row -- unchanged from existing working version --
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

    // -- Table -- unchanged --
    setupTable();
    layout->addWidget(m_tableView, 1);

    // -- Connections --
    connect(m_searchEdit, &QLineEdit::textChanged,
            this, &AssetListPage::onFiltersChanged);
    connect(m_statusCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AssetListPage::onFiltersChanged);
    connect(m_addBtn, &QPushButton::clicked,
            this, &AssetListPage::onAddAsset);
    connect(m_editBtn, &QPushButton::clicked,
            this, &AssetListPage::onEditAsset);
    connect(m_deleteBtn, &QPushButton::clicked,
            this, &AssetListPage::onDeleteAsset);
    connect(m_tableView, &QTableView::doubleClicked,
            this, &AssetListPage::onRowDoubleClicked);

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
    m_tableView->setCursor(Qt::PointingHandCursor);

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

    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &AssetListPage::onSelectionChanged);
}

// -- Filtering -- unchanged --------------------------------------------------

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

void AssetListPage::refresh()
{
    applyCurrentFilters();
}

void AssetListPage::filterByText(const QString& text)
{
    m_searchEdit->setText(text);
}

void AssetListPage::filterByStatus(const QString& status)
{
    int idx = m_statusCombo->findData(status);
    m_statusCombo->setCurrentIndex(idx >= 0 ? idx : 0);
}

// -- CRUD -- new ------------------------------------------------------------

int AssetListPage::selectedAssetId() const
{
    auto rows = m_tableView->selectionModel()->selectedRows();
    if (rows.isEmpty()) return -1;
    return m_model->assetAt(rows.first().row()).id;
}

void AssetListPage::onSelectionChanged()
{
    bool hasSelection = selectedAssetId() > 0;
    m_editBtn->setEnabled(hasSelection);
    m_deleteBtn->setEnabled(hasSelection);
}

void AssetListPage::onAddAsset()
{
    AssetFormDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        refresh();
        ToastWidget::show(window(), "Asset created successfully.",
                          ToastWidget::Success);
    }
}

void AssetListPage::onEditAsset()
{
    int id = selectedAssetId();
    if (id < 0) return;

    AssetFormDialog dlg(id, this);
    if (dlg.exec() == QDialog::Accepted) {
        refresh();
        ToastWidget::show(window(), "Asset updated successfully.",
                          ToastWidget::Success);
    }
}

void AssetListPage::onDeleteAsset()
{
    int id = selectedAssetId();
    if (id < 0) return;

    auto reply = QMessageBox::question(this, "Delete Asset",
        "Permanently delete this asset?\n\n"
        "This cannot be undone. Any assignment or maintenance "
        "history for this asset will also be removed.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    AssetService svc;
    if (svc.remove(id)) {
        refresh();
        ToastWidget::show(window(), "Asset deleted permanently.",
                          ToastWidget::Success);
    } else {
        ToastWidget::show(window(), "Failed to delete asset.",
                          ToastWidget::Error);
    }
}

void AssetListPage::onRowDoubleClicked(const QModelIndex&)
{
    onEditAsset();
}
