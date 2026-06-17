// MaintenanceLogDialog.cpp
#include "MaintenanceLogDialog.h"
#include "../../services/maintenanceservice.h"
#include "../../services/AssetService.h"
#include "../../core/Types.h"
#include "../../ui/components/toastwidget.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDate>

MaintenanceLogDialog::MaintenanceLogDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Log Maintenance Issue");
    setMinimumWidth(420);
    setModal(true);
    setupUi();
    loadAssets();
}

void MaintenanceLogDialog::setupUi()
{
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(0, 0, 0, 0);

    auto* formWidget = new QWidget(this);
    auto* form = new QFormLayout(formWidget);
    form->setContentsMargins(24, 20, 24, 20);
    form->setSpacing(14);
    form->setLabelAlignment(Qt::AlignLeft);

    auto addLabel = [](const QString& t) {
        auto* l = new QLabel(t);
        l->setStyleSheet(
            "color:#A8AEA8;font-size:11px;letter-spacing:0.05em;");
        return l;
    };

    m_assetCombo   = new QComboBox(formWidget);
    m_assetCombo->setFixedHeight(36);
    m_issueEdit    = new QTextEdit(formWidget);
    m_issueEdit->setPlaceholderText("Describe the issue...");
    m_issueEdit->setFixedHeight(72);
    m_reportedDate = new QDateEdit(QDate::currentDate(), formWidget);
    m_reportedDate->setCalendarPopup(true);
    m_reportedDate->setDisplayFormat("yyyy-MM-dd");
    m_reportedDate->setFixedHeight(36);
    m_technician   = new QLineEdit(formWidget);
    m_technician->setPlaceholderText("Technician name (optional)");
    m_technician->setFixedHeight(36);

    form->addRow(addLabel("ASSET *"),         m_assetCombo);
    form->addRow(addLabel("ISSUE *"),         m_issueEdit);
    form->addRow(addLabel("REPORTED DATE"),   m_reportedDate);
    form->addRow(addLabel("TECHNICIAN"),      m_technician);
    vl->addWidget(formWidget);

    auto* btnWidget = new QWidget(this);
    btnWidget->setStyleSheet(
        "border-top:1px solid rgba(159,232,112,0.1);");
    auto* btnRow = new QHBoxLayout(btnWidget);
    btnRow->setContentsMargins(24, 14, 24, 14);

    m_cancelBtn = new QPushButton("Cancel", this);
    m_cancelBtn->setObjectName("ghostBtn");
    m_cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(m_cancelBtn, &QPushButton::clicked,
            this, &QDialog::reject);

    m_submitBtn = new QPushButton("Log Issue", this);
    m_submitBtn->setObjectName("primaryBtn");
    m_submitBtn->setCursor(Qt::PointingHandCursor);
    connect(m_submitBtn, &QPushButton::clicked,
            this, &MaintenanceLogDialog::onSubmit);

    btnRow->addStretch();
    btnRow->addWidget(m_cancelBtn);
    btnRow->addWidget(m_submitBtn);
    vl->addWidget(btnWidget);
}

void MaintenanceLogDialog::loadAssets()
{
    AssetService svc;
    m_assetCombo->clear();
    m_assetCombo->addItem("-- Select Asset --", -1);
    for (const auto& a : svc.getAll()) {
        m_assetCombo->addItem(
            QString("[%1] %2").arg(a.asset_tag, a.name), a.id);
    }
}

bool MaintenanceLogDialog::validate()
{
    if (m_assetCombo->currentData().toInt() < 0) {
        QMessageBox::warning(this, "Validation", "Please select an asset.");
        return false;
    }
    if (m_issueEdit->toPlainText().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Issue description is required.");
        return false;
    }
    return true;
}

void MaintenanceLogDialog::onSubmit()
{
    if (!validate()) return;

    MaintenanceLog log;
    log.asset_id          = m_assetCombo->currentData().toInt();
    log.reported_date     = m_reportedDate->date().toString("yyyy-MM-dd");
    log.issue_description = m_issueEdit->toPlainText().trimmed();
    log.technician        = m_technician->text().trimmed();
    log.status            = "open";

    MaintenanceService svc;
    int newId = svc.create(log);
    if (newId > 0) {
        ToastWidget::show(parentWidget(),
            "Maintenance issue logged.", ToastWidget::Warning);
        accept();
    } else {
        ToastWidget::show(parentWidget(),
            "Failed to log issue.", ToastWidget::Error);
    }
}
