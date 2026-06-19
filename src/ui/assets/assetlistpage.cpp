#include "assetlistpage.h"
#include <QVBoxLayout>
#include <QTableView>
#include <QSqlTableModel>
#include <QHeaderView>
#include <QLabel>
#include <QDebug>

AssetListPage::AssetListPage(QWidget* parent) : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(20);

    auto* headerLbl = new QLabel("Asset Inventory", this);
    headerLbl->setStyleSheet("color: #F5F5F5; font-size: 28px; font-weight: bold; letter-spacing: 1px;");
    layout->addWidget(headerLbl);

    setupTable();
    refresh();
    layout->addWidget(m_tableView);
}

void AssetListPage::setupTable()
{
    m_tableView = new QTableView(this);
    m_model = new QSqlTableModel(this);
    m_model->setTable("assets");
    m_model->setEditStrategy(QSqlTableModel::OnFieldChange);

    m_tableView->setModel(m_model);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->verticalHeader()->setVisible(false);

    // High-fidelity dark mode table styling
    m_tableView->setStyleSheet(
        "QTableView { "
        "  background-color: rgba(20, 20, 20, 0.6); "
        "  alternate-background-color: rgba(30, 30, 30, 0.6); "
        "  border: 1px solid rgba(255, 255, 255, 0.05); "
        "  border-radius: 8px; "
        "  color: #E0E0E0; "
        "  gridline-color: rgba(255,255,255,0.05); "
        "}"
        "QHeaderView::section { "
        "  background-color: rgba(40, 40, 40, 0.9); "
        "  color: #888888; "
        "  font-weight: bold; "
        "  padding: 10px; "
        "  border: none; "
        "  border-bottom: 1px solid rgba(255,255,255,0.1); "
        "}"
        "QTableView::item { padding: 8px; }"
        "QTableView::item:selected { background-color: rgba(33, 150, 243, 0.3); color: #FFFFFF; }"
    );
}

void AssetListPage::refresh()
{
    m_model->select();
}

void AssetListPage::filterByText(const QString& text)
{
    if (text.isEmpty()) {
        m_model->setFilter("");
    } else {
        m_model->setFilter(QString("name LIKE '%%1%' OR asset_tag LIKE '%%1%'").arg(text));
    }
    m_model->select();
}

void AssetListPage::filterByStatus(const QString& status)
{
    if (status.isEmpty()) {
        m_model->setFilter("");
    } else {
        m_model->setFilter(QString("status = '%1'").arg(status));
    }
    m_model->select();
}
