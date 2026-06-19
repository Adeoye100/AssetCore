#ifndef ASSETLISTPAGE_H
#define ASSETLISTPAGE_H

#include <QWidget>

class QTableView;
class QSqlTableModel;
class QVBoxLayout;

class AssetListPage : public QWidget
{
    Q_OBJECT
public:
    explicit AssetListPage(QWidget* parent = nullptr);
    void refresh();
    void filterByText(const QString& text);
    void filterByStatus(const QString& status);

private:
    void setupTable();
    
    QTableView* m_tableView;
    QSqlTableModel* m_model;
};

#endif // ASSETLISTPAGE_H
