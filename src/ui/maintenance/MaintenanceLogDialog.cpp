#include "MaintenanceLogDialog.h"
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
#include <QLineEdit>
#include <QDateEdit>
#include <QDoubleSpinBox>

MaintenanceLogDialog::MaintenanceLogDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Log Maintenance"));
    setFixedSize(450, 350);
    setupUi();
}

void MaintenanceLogDialog::setupUi()
{
    this->setStyleSheet("QDialog { background-color: #2A2E2A; color: #F5F5F5; }");

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    auto* titleLabel = new QLabel(tr("Log Maintenance"), this);
    titleLabel->setObjectName("PageTitle");
    layout->addWidget(titleLabel);

    auto* form = new QFormLayout();
    form->setSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft);

    m_assetCombo = new QComboBox(this);
    m_assetCombo->setObjectName("SettingsInput");
    m_assetCombo->setFixedHeight(34);
    QSqlQuery q("SELECT id, asset_tag || ' — ' || name FROM assets ORDER BY asset_tag");
    while (q.next()) {
        m_assetCombo->addItem(q.value(1).toString(), q.value(0).toInt());
    }

    m_typeCombo = new QComboBox(this);
    m_typeCombo->setObjectName("SettingsInput");
    m_typeCombo->setFixedHeight(34);
    m_typeCombo->addItems({tr("Repair"), tr("Preventive"), tr("Inspection"), tr("Upgrade")});

    m_descEdit = new QLineEdit(this);
    m_descEdit->setObjectName("SettingsInput");
    m_descEdit->setFixedHeight(34);

    m_dateEdit = new QDateEdit(QDate::currentDate(), this);
    m_dateEdit->setObjectName("SettingsInput");
    m_dateEdit->setFixedHeight(34);
    m_dateEdit->setCalendarPopup(true);

    m_costSpin = new QDoubleSpinBox(this);
    m_costSpin->setObjectName("SettingsInput");
    m_costSpin->setFixedHeight(34);
    m_costSpin->setMaximum(999999.99);
    m_costSpin->setPrefix("$ ");

    auto* l1 = new QLabel(tr("Asset:"), this); l1->setObjectName("KpiLabel");
    auto* l2 = new QLabel(tr("Type:"), this); l2->setObjectName("KpiLabel");
    auto* l3 = new QLabel(tr("Description:"), this); l3->setObjectName("KpiLabel");
    auto* l4 = new QLabel(tr("Scheduled Date:"), this); l4->setObjectName("KpiLabel");
    auto* l5 = new QLabel(tr("Estimated Cost:"), this); l5->setObjectName("KpiLabel");

    form->addRow(l1, m_assetCombo);
    form->addRow(l2, m_typeCombo);
    form->addRow(l3, m_descEdit);
    form->addRow(l4, m_dateEdit);
    form->addRow(l5, m_costSpin);

    layout->addLayout(form);
    layout->addStretch();

    auto* buttons = new QHBoxLayout();
    auto* cancelBtn = new QPushButton(tr("Cancel"), this);
    cancelBtn->setStyleSheet("QPushButton { background: transparent; color: #A0A49E; border: 1px solid #3A3E3A; border-radius: 4px; padding: 6px 16px; font-weight: bold; } QPushButton:hover { background: #3A3E3A; }");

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
