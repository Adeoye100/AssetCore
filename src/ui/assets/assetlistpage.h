#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTableView>
#include "../../models/assettablemodel.h"

class AssetListPage : public QWidget
{
    Q_OBJECT
public:
    explicit AssetListPage(QWidget* parent = nullptr);

public slots:
    void refresh();
    void filterByText(const QString& text);
    void filterByStatus(const QString& status);

private slots:
    void onFiltersChanged();
    void onAddAsset();
    void onEditAsset();
    void onDeleteAsset();
    void onRowDoubleClicked(const QModelIndex& index);
    void onSelectionChanged();

private:
    void setupUi();
    void setupTable();
    void applyCurrentFilters();
    int  selectedAssetId() const;

    QLineEdit*       m_searchEdit  = nullptr;
    QComboBox*       m_statusCombo = nullptr;
    QPushButton*     m_addBtn      = nullptr;
    QPushButton*     m_editBtn     = nullptr;
    QPushButton*     m_deleteBtn   = nullptr;
    QTableView*      m_tableView   = nullptr;
    AssetTableModel* m_model       = nullptr;
};
