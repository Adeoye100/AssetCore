#pragma once
#include <QDialog>
#include <QComboBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QPushButton>

class MaintenanceLogDialog : public QDialog {
    Q_OBJECT
public:
    explicit MaintenanceLogDialog(QWidget* parent = nullptr);

private slots:
    void onSave();

private:
    void setupUi();
    
    QComboBox* m_assetCombo;
    QComboBox* m_typeCombo;
    QLineEdit* m_descEdit;
    QDateEdit* m_dateEdit;
    QDoubleSpinBox* m_costSpin;
    QPushButton* m_saveBtn;
};
