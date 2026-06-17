#pragma once
// ============================================================
//  AssignmentPage.h — All assignments table + return action
// ============================================================
#include <QWidget>
#include <QTableView>
#include <QComboBox>
#include <QPushButton>
#include "../../models/assignmentmodel.h"

class AssignmentPage : public QWidget
{
    Q_OBJECT
public:
    explicit AssignmentPage(QWidget* parent = nullptr);
    void refresh();

private slots:
    void onAssignAsset();
    void onReturnAsset();
    void onSelectionChanged();

private:
    QTableView*      m_table;
    AssignmentModel* m_model;
    QComboBox*       m_filterStatus;
    QPushButton*     m_assignBtn;
    QPushButton*     m_returnBtn;

    void setupUi();
    void setupConnections();
    int  selectedAssignmentId() const;
};