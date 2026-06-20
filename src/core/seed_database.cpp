#include "seed_database.h"
#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

static bool tableIsEmpty(const QString& table)
{
    auto q = Database::instance().prepare(
        QString("SELECT COUNT(*) FROM %1").arg(table));
    return q.exec() && q.next() && q.value(0).toInt() == 0;
}

void seedDemoData()
{
    if (!tableIsEmpty("categories")) {
        qDebug() << "Seed: data present, skipping.";
        return;
    }

    qDebug() << "Seed: inserting demo data...";
    auto& db = Database::instance();

    const QStringList cats = {
        "Computers","Monitors","Networking","Furniture","Peripherals"
    };
    for (const auto& cat : cats) {
        auto q = db.prepare(
            "INSERT INTO categories (name, created_at) "
            "VALUES (:name, datetime('now'))");
        q.bindValue(":name", cat);
        q.exec();
    }

    struct Emp { QString name, dept, email; };
    const QList<Emp> employees = {
        {"Adeoye Emmanuel", "Engineering", "ad@company.com"},
        {"Sarah Johnson",   "Marketing",   "sarah@company.com"},
        {"Mike Peters",     "Operations",  "mike@company.com"},
        {"Amaka Obi",       "Finance",     "amaka@company.com"},
        {"Tunde Bello",     "IT",          "tunde@company.com"},
    };
    for (const auto& e : employees) {
        auto q = db.prepare(
            "INSERT INTO employees "
            "(full_name, department, email, is_active, created_at) "
            "VALUES (:name, :dept, :email, 1, datetime('now'))");
        q.bindValue(":name",  e.name);
        q.bindValue(":dept",  e.dept);
        q.bindValue(":email", e.email);
        q.exec();
    }

    struct AssetRow {
        QString tag, name, status, location;
        int cat;
        double price;
    };
    const QList<AssetRow> assets = {
        {"AST-001", "MacBook Pro 14",     "assigned",    "Engineering", 1, 2499.00},
        {"AST-002", "Dell XPS 15",        "active",      "IT Room",     1, 1899.00},
        {"AST-003", "LG 27in 4K Monitor", "active",      "Design Lab",  2,  599.00},
        {"AST-004", "Cisco Switch 24P",   "active",      "Server Room", 3, 1200.00},
        {"AST-005", "Ergonomic Chair",    "active",      "Engineering", 4,  450.00},
        {"AST-006", "HP LaserJet Pro",    "maintenance", "Print Room",  5,  350.00},
        {"AST-007", "iPad Pro 12.9",      "assigned",    "Sales",       1,  999.00},
        {"AST-008", "Logitech MX Keys",   "active",      "Hot Desk",    5,   99.00},
        {"AST-009", "Sony WH-1000XM5",    "active",      "Engineering", 5,  349.00},
        {"AST-010", "Standing Desk",      "active",      "Design Lab",  4,  750.00},
    };
    for (const auto& a : assets) {
        auto q = db.prepare(R"(
            INSERT INTO assets
                (asset_tag, name, status, location, category_id,
                 purchase_price, created_at, updated_at)
            VALUES
                (:tag,:name,:status,:loc,:cat,:price,
                 datetime('now'),datetime('now'))
        )");
        q.bindValue(":tag",    a.tag);
        q.bindValue(":name",   a.name);
        q.bindValue(":status", a.status);
        q.bindValue(":loc",    a.location);
        q.bindValue(":cat",    a.cat);
        q.bindValue(":price",  a.price);
        qDebug() << "DEBUG seed SQL:" << q.lastQuery();
        qDebug() << "DEBUG seed bound:" << q.boundValues();
        if (!q.exec())
            qWarning() << "Seed asset failed:" << q.lastError().text();
    }

    qDebug() << "Seed complete: 5 categories, 5 employees, 10 assets.";
}
