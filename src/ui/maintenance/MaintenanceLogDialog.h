#pragma once
// MaintenanceLogDialog.h -- log a new maintenance issue
#include <QDialog>
#include <QComboBox>
#include <QDateEdit>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>

class MaintenanceLogDialog : public QDialog
{
    Q_OBJECT
public:
    explicit MaintenanceLogDialog(QWidget* parent = nullptr);

private slots:
    void onSubmit();

private:
    QComboBox*   m_assetCombo;
    QTextEdit*   m_issueEdit;
    QDateEdit*   m_reportedDate;
    QLineEdit*   m_technician;
    QPushButton* m_submitBtn;
    QPushButton* m_cancelBtn;

    void setupUi();
    void loadAssets();
    bool validate();
};
