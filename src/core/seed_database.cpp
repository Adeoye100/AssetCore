// src/core/seed_database.cpp
// Call seedDemoData() once from main.cpp after db.open() in DEBUG builds only
// #include "core/seed_database.h"

#include "seed_database.h"
#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

void seedDemoData()
{
    auto& db = Database::instance();

    // Only seed if the database is empty
    QSqlQuery check = db.prepare("SELECT COUNT(*) FROM assets");
    if (check.exec() && check.next() && check.value(0).toInt() > 0) {
        qDebug() << "Demo data already present — skipping seed";
        return;
    }

    QSqlQuery q(QSqlDatabase::database());
    auto exec = [&](const QString& sql) {
        if (!q.exec(sql))
            qWarning() << "Seed error:" << q.lastError().text() << "\nSQL:" << sql;
    };

    // ── Categories ────────────────────────────────────────────────────────
    exec("INSERT INTO categories (name, description, created_at) VALUES "
         "('Electronics','Computers, phones, peripherals', datetime('now'))");
    exec("INSERT INTO categories (name, description, created_at) VALUES "
         "('Furniture','Desks, chairs, shelving', datetime('now'))");
    exec("INSERT INTO categories (name, description, created_at) VALUES "
         "('Vehicles','Cars, motorcycles, vans', datetime('now'))");
    exec("INSERT INTO categories (name, description, created_at) VALUES "
         "('Software','Licenses and subscriptions', datetime('now'))");
    exec("INSERT INTO categories (name, description, created_at) VALUES "
         "('Tools','Power tools and hand tools', datetime('now'))");

    // ── Employees ─────────────────────────────────────────────────────────
    exec("INSERT INTO employees (full_name,email,department,position,phone,is_active,created_at) VALUES "
         "('Adeyemi Oluwaseun','adeyemi@company.ng','Engineering','Lead Developer','08012345678',1,datetime('now'))");
    exec("INSERT INTO employees (full_name,email,department,position,phone,is_active,created_at) VALUES "
         "('Chisom Nwosu','chisom@company.ng','Operations','Operations Manager','08023456789',1,datetime('now'))");
    exec("INSERT INTO employees (full_name,email,department,position,phone,is_active,created_at) VALUES "
         "('Babatunde Lawal','babs@company.ng','Finance','Accountant','08034567890',1,datetime('now'))");
    exec("INSERT INTO employees (full_name,email,department,position,phone,is_active,created_at) VALUES "
         "('Ngozi Eze','ngozi@company.ng','HR','HR Manager','08045678901',1,datetime('now'))");
    exec("INSERT INTO employees (full_name,email,department,position,phone,is_active,created_at) VALUES "
         "('Emeka Okafor','emeka@company.ng','Engineering','Backend Engineer','08056789012',1,datetime('now'))");

    // ── Assets ────────────────────────────────────────────────────────────
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-001','Dell Latitude E5570',1,'2023-01-15',450000,'Dana Computers','assigned','Engineering Office','Primary dev machine',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-002','HP LaserJet Pro M404',1,'2023-02-10',180000,'Zinox Technologies','active','Admin Block','Shared printer',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-003','Herman Miller Aeron',2,'2023-03-01',320000,'Furniture Plus NG','assigned','CEO Office','Ergonomic chair',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-004','Toyota Corolla 2020',3,'2022-06-20',8500000,'Toyota Nigeria','active','Parking Lot A','Company vehicle',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-005','Microsoft Office 365',4,'2024-01-01',95000,'Microsoft Nigeria','active','N/A','5 user license',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-006','MacBook Pro 14-inch',1,'2023-09-15',1200000,'Apple Store Lagos','assigned','Design Studio','Design team machine',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-007','Bosch Drill Set',5,'2023-04-12',45000,'Hardware World','maintenance','Maintenance Store','Sent for repair',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-008','Standing Desk 180cm',2,'2023-07-08',210000,'Workspace NG','active','Engineering Office','Height adjustable',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-009','iPhone 14 Pro',1,'2023-11-01',750000,'Slot Nigeria','assigned','Sales Department','Sales rep device',datetime('now'),datetime('now'))");
    exec("INSERT INTO assets (asset_tag,name,category_id,purchase_date,purchase_price,vendor,status,location,notes,created_at,updated_at) VALUES "
         "('AST-010','Kia Sportage 2022',3,'2023-05-30',12000000,'Kia Motors Nigeria','active','Parking Lot B','Executive vehicle',datetime('now'),datetime('now'))");

    // ── Assignments ───────────────────────────────────────────────────────
    exec("INSERT INTO assignments (asset_id,employee_id,assigned_date,assigned_by,notes,created_at) VALUES "
         "(1,1,'2023-01-20','IT Admin','Primary workstation',datetime('now'))");
    exec("INSERT INTO assignments (asset_id,employee_id,assigned_date,assigned_by,notes,created_at) VALUES "
         "(3,2,'2023-03-05','Admin','Office chair assignment',datetime('now'))");
    exec("INSERT INTO assignments (asset_id,employee_id,assigned_date,assigned_by,notes,created_at) VALUES "
         "(6,1,'2023-09-20','IT Admin','Design work',datetime('now'))");
    exec("INSERT INTO assignments (asset_id,employee_id,assigned_date,assigned_by,notes,created_at) VALUES "
         "(9,5,'2023-11-05','IT Admin','Field sales use',datetime('now'))");

    // ── Maintenance logs ──────────────────────────────────────────────────
    exec("INSERT INTO maintenance_logs (asset_id,reported_date,issue_description,cost,technician,status,notes,created_at) VALUES "
         "(7,'2024-01-10','Motor overheating during use',8500,'John Repairs Ltd','in_progress','Parts ordered',datetime('now'))");
    exec("INSERT INTO maintenance_logs (asset_id,reported_date,issue_description,cost,technician,status,notes,created_at) VALUES "
         "(1,'2023-12-01','Screen flickering intermittently',0,'In-house IT','resolved','Driver update fixed it',datetime('now'))");
    exec("INSERT INTO maintenance_logs (asset_id,reported_date,issue_description,cost,technician,status,notes,created_at) VALUES "
         "(4,'2024-02-15','AC unit not cooling properly',25000,'Toyota Service','open','Booked for service',datetime('now'))");

    qDebug() << "✓ Demo data seeded: 5 categories, 5 employees, 10 assets, 4 assignments, 3 maintenance logs";
}
