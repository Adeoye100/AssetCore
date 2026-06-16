#include "AssignmentPage.h"
#include "AssignDialog.h"
#include "../../ui/components/toastwidget.h"
  ✏️   assetformdialog.cpp  →  assignmentservice.h  ➜  AssignmentService.h
#include "../../services/AssignmentService.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>

AssignmentPage::AssignmentPage(QWidget* parent) : QWidget(parent)
{
    setupUi();
    setupConnections();
    m_model->refresh();
}

void AssignmentPage::setupUi()
{
    auto* vl = new QVBoxLayout(this);
    vl->setContentsMargins(24, 24, 24, 24);
    vl->setSpacing(16);

    // ── Header ──
    auto* headerRow = new QHBoxLayout();
    auto* title = new QLabel("Assignments", this);
    QFont tf("EB Garamond"); tf.setPointSize(22);
    title->setFont(tf);
    title->setStyleSheet("color:#F5F5F5;");

    m_assignBtn = new QPushButton("  + Assign Asset", this);
    m_assignBtn->setObjectName("primaryBtn");
    m_assignBtn->setCursor(Qt::PointingHandCursor);

    m_returnBtn = new QPushButton("Return Asset", this);
    m_returnBtn->setObjectName("ghostBtn");
    m_returnBtn->setCursor(Qt::PointingHandCursor);
    m_returnBtn->setEnabled(false);

    headerRow->addWidget(title);
    headerRow->addStretch();
    headerRow->addWidget(m_returnBtn);
    headerRow->addWidget(m_assignBtn);
    vl->addLayout(headerRow);

    // ── Filter bar ──
    auto* filterRow = new QHBoxLayout();
    auto* filterLabel = new QLabel("Show:", this);
    filterLabel->setStyleSheet("color:#A8AEA8;");
    m_filterStatus = new QComboBox(this);
    m_filterStatus->addItems({"All Assignments", "Active Only", "Returned"});
    m_filterStatus->setFixedHeight(34);
    filterRow->addWidget(filterLabel);
    filterRow->addWidget(m_filterStatus);
    filterRow->addStretch();
    vl->addLayout(filterRow);

    // ── Table ──
    m_model = new AssignmentModel(this);
    m_table = new QTableView(this);
    m_table->setModel(m_model);
    m_table->setObjectName("assetTable");
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->setDefaultSectionSize(48);
    m_table->setCursor(Qt::PointingHandCursor);
    vl->addWidget(m_table);
}

void AssignmentPage::setupConnections()
{
    connect(m_assignBtn, &QPushButton::clicked,
            this, &AssignmentPage::onAssignAsset);
    connect(m_returnBtn, &QPushButton::clicked,
            this, &AssignmentPage::onReturnAsset);
    connect(m_table->selectionModel(),
            &QItemSelectionModel::selectionChanged,
            this, &AssignmentPage::onSelectionChanged);
}

void AssignmentPage::onAssignAsset()
{
    AssignDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) refresh();
}

void AssignmentPage::onReturnAsset()
{
    int id = selectedAssignmentId();
    if (id < 0) return;

    auto reply = QMessageBox::question(this, "Return Asset",
                                       "Mark this asset as returned?",
                                       QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        AssignmentService svc;
        if (svc.returnAsset(id)) {
            ToastWidget::show(window(), "Asset returned successfully.",
                              ToastWidget::Success);
            refresh();
        } else {
            ToastWidget::show(window(), "Return failed.", ToastWidget::Error);
        }
    }
}

void AssignmentPage::onSelectionChanged()
{
    int id = selectedAssignmentId();
    if (id < 0) { m_returnBtn->setEnabled(false); return; }

    // Only enable Return for active (not yet returned) assignments
    AssignmentService svc;
    auto a = svc.getById(id);
    m_returnBtn->setEnabled(a.has_value() && a->returned_date.isEmpty());
}

int AssignmentPage::selectedAssignmentId() const
{
    auto rows = m_table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return -1;
    return m_model->assignmentAt(rows.first().row()).id;
}

void AssignmentPage::refresh()
{
    m_model->refresh();
    m_returnBtn->setEnabled(false);
