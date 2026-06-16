  ✏️   assetlistpage.cpp  →  AssetListPage.h  ➜  assetlistpage.h
#include "assetlistpage.h"
  ✏️   assetlistpage.cpp  →  AssetFormDialog.h  ➜  assetformdialog.h
#include "assetformdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QFont>

AssetListPage::AssetListPage(QWidget* parent) : QWidget(parent) {
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24, 24, 24, 24);
    vl->setSpacing(16);
    
    // ── Header row ──
    auto* headerRow = new QHBoxLayout();
    auto* title = new QLabel("Assets");
    QFont titleFont("EB Garamond"); titleFont.setPointSize(22);
    title->setFont(titleFont);
    title->setStyleSheet("color: #F5F5F5;");
    
    m_addBtn = new QPushButton("  + Add Asset");
    m_addBtn->setObjectName("primaryBtn");
    m_addBtn->setCursor(Qt::PointingHandCursor);
    
    headerRow->addWidget(title);
    headerRow->addStretch();
    headerRow->addWidget(m_addBtn);
    vl->addLayout(headerRow);
    
    // ── Filter bar ──
    auto* filterRow = new QHBoxLayout();
    
    m_search = new QLineEdit();
    m_search->setPlaceholderText("Search by name, tag, serial...");
    m_search->setObjectName("searchInput");
    m_search->setFixedHeight(36);
    
    m_statusFilter = new QComboBox();
    m_statusFilter->addItems({"All Status","active","assigned",
                              "maintenance","retired"});
    
    m_categoryFilter = new QComboBox();
    m_categoryFilter->addItems({"All Categories","Electronics",
                                "Furniture","Vehicles","Software","Other"});
    
    filterRow->addWidget(m_search, 2);
    filterRow->addWidget(m_statusFilter, 1);
    filterRow->addWidget(m_categoryFilter, 1);
    vl->addLayout(filterRow);
    
    // ── Table ──
    m_model = new AssetTableModel(this);
    m_table = new QTableView(this);
    m_table->setModel(m_model);
    m_table->setObjectName("assetTable");
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(false);
    m_table->setSortingEnabled(true);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setDefaultAlignment(
        Qt::AlignLeft | Qt::AlignVCenter);
    m_table->setShowGrid(false);
    m_table->setRowHeight(0, 48);
    m_table->verticalHeader()->setDefaultSectionSize(48);
    m_table->setCursor(Qt::PointingHandCursor);
    vl->addWidget(m_table);
    
    // ── Connections ──
    connect(m_table, &QTableView::doubleClicked,
            this, &AssetListPage::onRowDoubleClicked);
    connect(m_addBtn, &QPushButton::clicked,
            this, &AssetListPage::onAddAsset);
    connect(m_search, &QLineEdit::textChanged,
            this, &AssetListPage::onFilterChanged);
    connect(m_statusFilter, &QComboBox::currentTextChanged,
            this, &AssetListPage::onFilterChanged);
    
    m_model->refresh();
}

void AssetListPage::onRowDoubleClicked(const QModelIndex& index) {
    emit assetSelected(m_model->assetIdAt(index.row()));
}

void AssetListPage::onFilterChanged() {
    QString status = m_statusFilter->currentIndex() == 0
                         ? "" : m_statusFilter->currentText();
    m_model->refresh(status, "", m_search->text().trimmed());
}

void AssetListPage::refresh() { m_model->refresh(); }

void AssetListPage::onSearchChanged(const QString& text) {
    m_search->setText(text);
}

void AssetListPage::onAddAsset() {
    AssetFormDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) refresh();
