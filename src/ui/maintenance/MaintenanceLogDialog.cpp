#include "MaintenanceLogDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDate>

MaintenanceLogDialog::MaintenanceLogDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Log Maintenance"));
    setFixedSize(450, 350);
    setupUi();
}

void MaintenanceLogDialog::setupUi()
{
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();

    m_assetCombo = new QComboBox(this);
    QSqlQuery q("SELECT id, asset_tag || ' — ' || name FROM assets ORDER BY asset_tag");
    while (q.next()) {
        m_assetCombo->addItem(q.value(1).toString(), q.value(0).toInt());
    }

    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItems({tr("Repair"), tr("Preventive"), tr("Inspection"), tr("Upgrade")});

    m_descEdit = new QLineEdit(this);
    m_dateEdit = new QDateEdit(QDate::currentDate(), this);
    m_dateEdit->setCalendarPopup(true);

    m_costSpin = new QDoubleSpinBox(this);
    m_costSpin->setMaximum(999999.99);
    m_costSpin->setPrefix("$ ");

    form->addRow(tr("Asset:"), m_assetCombo);
    form->addRow(tr("Type:"), m_typeCombo);
    form->addRow(tr("Description:"), m_descEdit);
    form->addRow(tr("Scheduled Date:"), m_dateEdit);
    form->addRow(tr("Estimated Cost:"), m_costSpin);

    layout->addLayout(form);
    layout->addStretch();

    auto* buttons = new QHBoxLayout();
    auto* cancelBtn = new QPushButton(tr("Cancel"), this);
    m_saveBtn = new QPushButton(tr("Save"), this);
    m_saveBtn->setObjectName("PrimaryButton");

    buttons->addStretch();
    buttons->addWidget(cancelBtn);
    buttons->addWidget(m_saveBtn);
    layout->addLayout(buttons);

    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_saveBtn, &QPushButton::clicked, this, &MaintenanceLogDialog::onSave);
}

void MaintenanceLogDialog::onSave()
{
    int assetId = m_assetCombo->currentData().toInt();
    QString description = m_typeCombo->currentText() + ": " + m_descEdit->text();
    QString date = m_dateEdit->date().toString(Qt::ISODate);
    double cost = m_costSpin->value();

    if (assetId <= 0) {
        QMessageBox::warning(this, tr("Error"), tr("Please select an asset."));
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO maintenance_logs (asset_id, reported_date, issue_description, cost, status, created_at) "
              "VALUES (:assetId, :date, :desc, :cost, 'open', datetime('now'))");
    q.bindValue(":assetId", assetId);
    q.bindValue(":date", date);
    q.bindValue(":desc", description);
    q.bindValue(":cost", cost);

    if (q.exec()) {
        // Update asset status to maintenance
        QSqlQuery q2;
        q2.prepare("UPDATE assets SET status = 'maintenance' WHERE id = :id");
        q2.bindValue(":id", assetId);
        q2.exec();
        accept();
    } else {
        QMessageBox::critical(this, tr("Database Error"), q.lastError().text());
    }
}
