#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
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

private:
    void setupUi();
    void setupTable();
    void applyCurrentFilters();

    QLineEdit*       m_searchEdit  = nullptr;
    QComboBox*       m_statusCombo = nullptr;
    QTableView*      m_tableView   = nullptr;
    AssetTableModel* m_model       = nullptr;
};
