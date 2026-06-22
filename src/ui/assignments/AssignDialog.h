#pragma once
#include <QDialog>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>

class AssignDialog : public QDialog {
    Q_OBJECT
public:
    explicit AssignDialog(QWidget* parent = nullptr);

private slots:
    void onConfirm();

private:
    void setupUi();
    
    QComboBox* m_assetCombo;
    QComboBox* m_employeeCombo;
    QDateEdit* m_dateEdit;
    QPushButton* m_confirmBtn;
};
