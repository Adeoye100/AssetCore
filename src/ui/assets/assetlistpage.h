#pragma once
// assetlistpage.h -- main asset list with search + filter
#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include "../../models/assettablemodel.h"

class AssetListPage : public QWidget
{
    Q_OBJECT
public:
    explicit AssetListPage(QWidget* parent = nullptr);
    void refresh();
    void filterByText(const QString& text);

private slots:
    void onAddAsset();
    void onRowDoubleClicked(const QModelIndex& index);

private:
    QTableView*      m_table;
    AssetTableModel* m_model;
    QPushButton*     m_addBtn;

    void setupUi();
    void setupConnections();
};
