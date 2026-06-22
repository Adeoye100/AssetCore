#pragma once
#include <QWidget>
#include <QTableView>
#include <QSqlQueryModel>
#include <QComboBox>
#include <QPushButton>

class AssignmentPage : public QWidget {
    Q_OBJECT
public:
    explicit AssignmentPage(QWidget* parent = nullptr);
    void refresh();

private slots:
    void onAssignRequested();
    void onFilterChanged();
    void onCustomContextMenu(const QPoint& pos);
    void onMarkReturned();

private:
    void setupUi();
    
    QTableView*      m_view;
    QSqlQueryModel*  m_model;
    QComboBox*       m_statusFilter;
    QComboBox*       m_employeeFilter;
    QPushButton*     m_assignBtn;
};
