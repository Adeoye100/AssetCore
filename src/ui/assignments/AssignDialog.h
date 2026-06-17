#pragma once
// ============================================================
//  AssignDialog.h — Dialog to assign an asset to an employee
// ============================================================
#include <QDialog>
#include <QComboBox>
#include <QDateEdit>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>

class AssignDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AssignDialog(QWidget* parent = nullptr);

private slots:
    void onSubmit();

private:
    QComboBox*   m_assetCombo;
    QComboBox*   m_employeeCombo;
    QDateEdit*   m_assignedDate;
    QLineEdit*   m_assignedBy;
    QTextEdit*   m_notes;
    QPushButton* m_submitBtn;
    QPushButton* m_cancelBtn;

    void setupUi();
    void loadAssets();
    void loadEmployees();
    bool validate();
};