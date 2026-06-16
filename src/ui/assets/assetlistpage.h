#pragma once
#include <QWidget>
#include <QTableView>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include "../../models/assettablemodel.h"

class AssetListPage : public QWidget {
    Q_OBJECT
signals:
    void assetSelected(int assetId);
public slots:
    void refresh();
    void onSearchChanged(const QString& text);
public:
    explicit AssetListPage(QWidget* parent = nullptr);
private slots:
    void onRowDoubleClicked(const QModelIndex& index);
    void onAddAsset();
    void onFilterChanged();
private:
    QTableView*      m_table;
    AssetTableModel* m_model;
    QLineEdit*       m_search;
    QComboBox*       m_statusFilter;
    QComboBox*       m_categoryFilter;
    QPushButton*     m_addBtn;
};
