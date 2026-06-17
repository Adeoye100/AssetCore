#include "AssignDialog.h"
#include "../../services/AssetService.h"
#include "../../services/employeeservice.h"
#include "../../services/assignmentservice.h"
#include "../../core/Types.h"
#include "../../ui/components/toastwidget.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDate>

AssignDialog::AssignDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("Assign Asset");
    setMinimumWidth(440);
    setModal(true);
    setupUi();
    loadAssets();
    loadEmployees();
}

void AssignDialog::setupUi()
{
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(0, 0, 0, 0);
    vl->setSpacing(0);

    // Title bar
    auto* titleBar = new QWidget(this);
    titleBar->setStyleSheet("border-bottom:1px solid rgba(159,232,112,0.1);");
    auto* tbl = new QVBoxLayout(titleBar);
    tbl->setContentsMargins(24, 20, 24, 16);
    auto* titleLbl = new QLabel("Assign Asset to Employee", titleBar);
    titleLbl->setStyleSheet("color:#F5F5F5; font-size:16px; font-weight:500;");
    tbl->addWidget(titleLbl);
    vl->addWidget(titleBar);

    // Form area
    auto* formWidget = new QWidget(this);
    auto* form = new QFormLayout(formWidget);
    form->setContentsMargins(24, 20, 24, 20);
    form->setSpacing(14);
    form->setLabelAlignment(Qt::AlignLeft);

    auto addLabel = [](const QString& t) {
        auto* l = new QLabel(t);
        l->setStyleSheet("color:#A8AEA8; font-size:11px; letter-spacing:0.05em;");
        return l;
    };

    m_assetCombo    = new QComboBox(formWidget);
    m_assetCombo->setFixedHeight(36);
    m_employeeCombo = new QComboBox(formWidget);
    m_employeeCombo->setFixedHeight(36);
    m_assignedDate  = new QDateEdit(formWidget);
    m_assignedDate->setCalendarPopup(true);
    m_assignedDate->setDate(QDate::currentDate());
    m_assignedDate->setDisplayFormat("yyyy-MM-dd");
    m_assignedDate->setFixedHeight(36);
    m_assignedBy    = new QLineEdit(formWidget);
    m_assignedBy->setPlaceholderText("Your name / admin name");
    m_assignedBy->setFixedHeight(36);
    m_notes         = new QTextEdit(formWidget);
    m_notes->setPlaceholderText("Reason for assignment, accessories included...");
    m_notes->setFixedHeight(72);

    form->addRow(addLabel("ASSET *"),          m_assetCombo);
    form->addRow(addLabel("ASSIGN TO *"),      m_employeeCombo);
    form->addRow(addLabel("ASSIGNMENT DATE"),  m_assignedDate);
    form->addRow(addLabel("ASSIGNED BY"),      m_assignedBy);
    form->addRow(addLabel("NOTES"),            m_notes);
    vl->addWidget(formWidget);

    // Button row
    auto* btnWidget = new QWidget(this);
    btnWidget->setStyleSheet("border-top:1px solid rgba(159,232,112,0.1);");
    auto* btnRow = new QHBoxLayout(btnWidget);
    btnRow->setContentsMargins(24, 14, 24, 14);

    m_cancelBtn = new QPushButton("Cancel", this);
    m_cancelBtn->setObjectName("ghostBtn");
    m_cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    m_submitBtn = new QPushButton("Confirm Assignment", this);
    m_submitBtn->setObjectName("primaryBtn");
    m_submitBtn->setCursor(Qt::PointingHandCursor);
    connect(m_submitBtn, &QPushButton::clicked, this, &AssignDialog::onSubmit);

    btnRow->addStretch();
    btnRow->addWidget(m_cancelBtn);
    btnRow->addWidget(m_submitBtn);
    vl->addWidget(btnWidget);
}

void AssignDialog::loadAssets()
{
    AssetService svc;
    m_assetCombo->clear();
    m_assetCombo->addItem("— Select Asset —", -1);
    // Only show active (unassigned) assets
    for (const auto& a : svc.getAll("active")) {
        m_assetCombo->addItem(
            QString("[%1] %2").arg(a.asset_tag, a.name), a.id);
    }
}

void AssignDialog::loadEmployees()
{
    EmployeeService svc;
    m_employeeCombo->clear();
    m_employeeCombo->addItem("— Select Employee —", -1);
    for (const auto& e : svc.getAll(true)) { // active only
        m_employeeCombo->addItem(
            QString("%1 (%2)").arg(e.full_name, e.department), e.id);
    }
}

bool AssignDialog::validate()
{
    if (m_assetCombo->currentData().toInt() < 0) {
        QMessageBox::warning(this, "Validation", "Please select an asset.");
        return false;
    }
    if (m_employeeCombo->currentData().toInt() < 0) {
        QMessageBox::warning(this, "Validation", "Please select an employee.");
        return false;
    }
    return true;
}

void AssignDialog::onSubmit()
{
    if (!validate()) return;

    Assignment a;
    a.asset_id      = m_assetCombo->currentData().toInt();
    a.employee_id   = m_employeeCombo->currentData().toInt();
    a.assigned_date = m_assignedDate->date().toString("yyyy-MM-dd");
    a.assigned_by   = m_assignedBy->text().trimmed();
    a.notes         = m_notes->toPlainText().trimmed();

    AssignmentService svc;
    int newId = svc.assign(a);

    if (newId > 0) {
        ToastWidget::show(parentWidget(),
                          "Asset assigned successfully.", ToastWidget::Success);
        accept();
    } else {
        ToastWidget::show(parentWidget(),
                          "Assignment failed. Check logs.", ToastWidget::Error);
    }
}