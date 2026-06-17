// assetlistpage.cpp
#include "assetlistpage.h"
#include "../assets/assetformdialog.h"
#include "../../ui/components/toastwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFont>
#include <QHeaderView>

AssetListPage::AssetListPage(QWidget* parent) : QWidget(parent)
{
    setupUi();
    setupConnections();
    m_model->refresh();
}

void AssetListPage::setupUi()
{
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24, 24, 24, 24);
    vl->setSpacing(16);

    auto* headerRow = new QHBoxLayout();
    auto* title = new QLabel("Assets", this);
    QFont f; f.setPointSize(22);
    title->setFont(f);
    title->setStyleSheet("color:#F5F5F5;");

    m_addBtn = new QPushButton("  + Add Asset", this);
    m_addBtn->setObjectName("primaryBtn");
    m_addBtn->setCursor(Qt::PointingHandCursor);

    headerRow->addWidget(title);
    headerRow->addStretch();
    headerRow->addWidget(m_addBtn);
    vl->addLayout(headerRow);

    m_model = new AssetTableModel(this);
    m_table = new QTableView(this);
    m_table->setModel(m_model);
    m_table->setObjectName("assetTable");
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setDefaultAlignment(
        Qt::AlignLeft | Qt::AlignVCenter);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->setDefaultSectionSize(48);
    m_table->setCursor(Qt::PointingHandCursor);
    vl->addWidget(m_table);
}

void AssetListPage::setupConnections()
{
    connect(m_addBtn, &QPushButton::clicked,
            this, &AssetListPage::onAddAsset);
    connect(m_table, &QTableView::doubleClicked,
            this, &AssetListPage::onRowDoubleClicked);
}

void AssetListPage::refresh()
{
    m_model->refresh();
}

void AssetListPage::filterByText(const QString& text)
{
    m_model->refresh("", "", text);
}

void AssetListPage::onAddAsset()
{
    AssetFormDialog dlg(-1, this);
    if (dlg.exec() == QDialog::Accepted) refresh();
}

void AssetListPage::onRowDoubleClicked(const QModelIndex& index)
{
    Asset a = m_model->assetAt(index.row());
    AssetFormDialog dlg(a.id, this);
    if (dlg.exec() == QDialog::Accepted) refresh();
}
