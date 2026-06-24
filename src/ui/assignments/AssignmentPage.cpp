#include "AssignmentPage.h"
#include "AssignDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QMenu>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>

AssignmentPage::AssignmentPage(QWidget* parent) : QWidget(parent)
{
    setupUi();
    refresh();
}

void AssignmentPage::setupUi()
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 28, 32, 28);
    mainLayout->setSpacing(20);

    // Header
    auto* header = new QHBoxLayout();
    auto* title = new QLabel(tr("Assignments"), this);
    title->setObjectName("PageTitle");
    
    m_assignBtn = new QPushButton(tr("+ ASSIGN ASSET"), this);
    m_assignBtn->setObjectName("PrimaryButton");
    connect(m_assignBtn, &QPushButton::clicked, this, &AssignmentPage::onAssignRequested);

    header->addWidget(title);
    header->addStretch();
    header->addWidget(m_assignBtn);
    mainLayout->addLayout(header);

    // Filters
    auto* filterRow = new QHBoxLayout();
    m_statusFilter = new QComboBox(this);
    m_statusFilter->addItem(tr("All Statuses"), "all");
    m_statusFilter->addItem(tr("Active"), "active");
    m_statusFilter->addItem(tr("Returned"), "returned");
    m_statusFilter->setFixedWidth(150);
    m_statusFilter->setObjectName("SettingsInput");
    
    m_employeeFilter = new QComboBox(this);
    m_employeeFilter->addItem(tr("All Employees"), 0);
    m_employeeFilter->setFixedWidth(200);
    m_employeeFilter->setObjectName("SettingsInput");

    filterRow->addWidget(m_statusFilter);
    filterRow->addWidget(m_employeeFilter);
    filterRow->addStretch();
    mainLayout->addLayout(filterRow);

    // Table
    m_view = new QTableView(this);
    m_view->setAlternatingRowColors(true);
    m_view->setShowGrid(false);
    m_model = new QSqlQueryModel(this);
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->verticalHeader()->setVisible(false);
    m_view->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_view, &QTableView::customContextMenuRequested, this, &AssignmentPage::onCustomContextMenu);
    
    mainLayout->addWidget(m_view);

    // Populate employee filter
    QSqlQuery q("SELECT id, full_name FROM employees ORDER BY full_name");
    while (q.next()) {
        m_employeeFilter->addItem(q.value(1).toString(), q.value(0).toInt());
    }

    connect(m_statusFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AssignmentPage::onFilterChanged);
    connect(m_employeeFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AssignmentPage::onFilterChanged);
}

void AssignmentPage::refresh()
{
    QString sql = R"(
        SELECT
          ag.id,
          a.asset_tag || ' — ' || a.name AS asset,
          e.full_name AS employee,
          ag.assigned_date,
          COALESCE(ag.returned_date, '—') AS return_date,
          CASE WHEN (ag.returned_date IS NULL OR ag.returned_date = '') THEN 'Active' ELSE 'Returned' END AS status
        FROM assignments ag
        JOIN assets a ON a.id = ag.asset_id
        JOIN employees e ON e.id = ag.employee_id
    )";

    QStringList filters;
    if (m_statusFilter->currentData().toString() == "active") {
        filters << "(ag.returned_date IS NULL OR ag.returned_date = '')";
    } else if (m_statusFilter->currentData().toString() == "returned") {
        filters << "(ag.returned_date IS NOT NULL AND ag.returned_date != '')";
    }

    if (m_employeeFilter->currentData().toInt() > 0) {
        filters << QString("ag.employee_id = %1").arg(m_employeeFilter->currentData().toInt());
    }

    if (!filters.isEmpty()) {
        sql += " WHERE " + filters.join(" AND ");
    }

    sql += " ORDER BY ag.assigned_date DESC";

    m_model->setQuery(sql);
    
    m_model->setHeaderData(0, Qt::Horizontal, tr("ID"));
    m_model->setHeaderData(1, Qt::Horizontal, tr("ASSET"));
    m_model->setHeaderData(2, Qt::Horizontal, tr("EMPLOYEE"));
    m_model->setHeaderData(3, Qt::Horizontal, tr("ASSIGNED DATE"));
    m_model->setHeaderData(4, Qt::Horizontal, tr("RETURN DATE"));
    m_model->setHeaderData(5, Qt::Horizontal, tr("STATUS"));
}

void AssignmentPage::onAssignRequested()
{
    AssignDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        refresh();
    }
}

void AssignmentPage::onFilterChanged()
{
    refresh();
}

void AssignmentPage::onCustomContextMenu(const QPoint& pos)
{
    QModelIndex index = m_view->indexAt(pos);
    if (!index.isValid()) return;

    QString status = m_model->data(m_model->index(index.row(), 5)).toString();
    if (status == "Returned") return;

    QMenu menu(this);
    QAction* returnAct = menu.addAction(tr("Mark Returned"));
    connect(returnAct, &QAction::triggered, this, &AssignmentPage::onMarkReturned);
    menu.exec(m_view->viewport()->mapToGlobal(pos));
}

void AssignmentPage::onMarkReturned()
{
    int row = m_view->currentIndex().row();
    int id = m_model->data(m_model->index(row, 0)).toInt();

    QSqlQuery q;
    q.prepare("UPDATE assignments SET returned_date = :date WHERE id = :id");
    q.bindValue(":date", QDate::currentDate().toString(Qt::ISODate));
    q.bindValue(":id", id);
    
    if (q.exec()) {
        // Also update asset status back to active
        QSqlQuery q2;
        q2.prepare("UPDATE assets SET status = 'active' WHERE id = (SELECT asset_id FROM assignments WHERE id = :id)");
        q2.bindValue(":id", id);
        q2.exec();
        refresh();
    }
}
