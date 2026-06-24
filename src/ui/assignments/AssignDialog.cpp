#include "AssignDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDate>
#include <QPushButton>
#include <QComboBox>
#include <QDateEdit>
#include <QDate>

AssignDialog::AssignDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Assign Asset"));
    setFixedSize(400, 300);
    setupUi();
}

void AssignDialog::setupUi()
{
    this->setStyleSheet("QDialog { background-color: #2A2E2A; color: #F5F5F5; }");

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    auto* titleLabel = new QLabel(tr("Assign Asset"), this);
    titleLabel->setObjectName("PageTitle");
    layout->addWidget(titleLabel);

    auto* form = new QFormLayout();
    form->setSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft);

    m_assetCombo = new QComboBox(this);
    m_assetCombo->setObjectName("SettingsInput");
    m_assetCombo->setFixedHeight(34);
    QSqlQuery q1("SELECT id, asset_tag || ' — ' || name FROM assets WHERE status = 'active' ORDER BY asset_tag");
    while (q1.next()) {
        m_assetCombo->addItem(q1.value(1).toString(), q1.value(0).toInt());
    }

    m_employeeCombo = new QComboBox(this);
    m_employeeCombo->setObjectName("SettingsInput");
    m_employeeCombo->setFixedHeight(34);
    QSqlQuery q2("SELECT id, full_name FROM employees ORDER BY full_name");
    while (q2.next()) {
        m_employeeCombo->addItem(q2.value(1).toString(), q2.value(0).toInt());
    }

    m_dateEdit = new QDateEdit(QDate::currentDate(), this);
    m_dateEdit->setObjectName("SettingsInput");
    m_dateEdit->setFixedHeight(34);
    m_dateEdit->setCalendarPopup(true);

    auto* label1 = new QLabel(tr("Asset:"), this);
    label1->setObjectName("KpiLabel");
    form->addRow(label1, m_assetCombo);

    auto* label2 = new QLabel(tr("Employee:"), this);
    label2->setObjectName("KpiLabel");
    form->addRow(label2, m_employeeCombo);

    auto* label3 = new QLabel(tr("Assigned Date:"), this);
    label3->setObjectName("KpiLabel");
    form->addRow(label3, m_dateEdit);

    layout->addLayout(form);
    layout->addStretch();

    auto* buttons = new QHBoxLayout();
    auto* cancelBtn = new QPushButton(tr("Cancel"), this);
    cancelBtn->setObjectName("SecondaryButton"); // Need to define this in QSS or use inline
    cancelBtn->setStyleSheet("QPushButton { background: transparent; color: #A0A49E; border: 1px solid #3A3E3A; border-radius: 4px; padding: 6px 16px; font-weight: bold; } QPushButton:hover { background: #3A3E3A; }");

    m_confirmBtn = new QPushButton(tr("Confirm"), this);
    m_confirmBtn->setObjectName("PrimaryButton");
    
    buttons->addStretch();
    buttons->addWidget(cancelBtn);
    buttons->addWidget(m_confirmBtn);
    layout->addLayout(buttons);

    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_confirmBtn, &QPushButton::clicked, this, &AssignDialog::onConfirm);
}

void AssignDialog::onConfirm()
{
    int assetId = m_assetCombo->currentData().toInt();
    int employeeId = m_employeeCombo->currentData().toInt();
    QString date = m_dateEdit->date().toString(Qt::ISODate);

    if (assetId <= 0 || employeeId <= 0) {
        QMessageBox::warning(this, tr("Error"), tr("Please select both an asset and an employee."));
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO assignments (asset_id, employee_id, assigned_date, created_at) "
              "VALUES (:assetId, :employeeId, :date, datetime('now'))");
    q.bindValue(":assetId", assetId);
    q.bindValue(":employeeId", employeeId);
    q.bindValue(":date", date);

    if (q.exec()) {
        QSqlQuery q2;
        q2.prepare("UPDATE assets SET status = 'assigned' WHERE id = :id");
        q2.bindValue(":id", assetId);
        q2.exec();
        accept();
    } else {
        QMessageBox::critical(this, tr("Database Error"), q.lastError().text());
    }
}
