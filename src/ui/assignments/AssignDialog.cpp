#include "AssignDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDate>

AssignDialog::AssignDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Assign Asset"));
    setFixedSize(400, 300);
    setupUi();
}

void AssignDialog::setupUi()
{
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();

    m_assetCombo = new QComboBox(this);
    QSqlQuery q1("SELECT id, asset_tag || ' — ' || name FROM assets WHERE status = 'active' ORDER BY asset_tag");
    while (q1.next()) {
        m_assetCombo->addItem(q1.value(1).toString(), q1.value(0).toInt());
    }

    m_employeeCombo = new QComboBox(this);
    QSqlQuery q2("SELECT id, full_name FROM employees ORDER BY full_name");
    while (q2.next()) {
        m_employeeCombo->addItem(q2.value(1).toString(), q2.value(0).toInt());
    }

    m_dateEdit = new QDateEdit(QDate::currentDate(), this);
    m_dateEdit->setCalendarPopup(true);

    form->addRow(tr("Asset:"), m_assetCombo);
    form->addRow(tr("Employee:"), m_employeeCombo);
    form->addRow(tr("Assigned Date:"), m_dateEdit);

    layout->addLayout(form);
    layout->addStretch();

    auto* buttons = new QHBoxLayout();
    auto* cancelBtn = new QPushButton(tr("Cancel"), this);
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
