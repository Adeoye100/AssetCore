#include "AssetService.h"
#include "../core/database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

// QT_PORT: These are identical to server/src/db/queries.ts exports.
// When updating one, update both.

const QString AssetService::SQL_GET_ALL = R"(
    SELECT a.*, c.name AS category_name,
           COALESCE(e.full_name, 'Unassigned') AS assigned_to_name,
           asn.employee_id AS assigned_employee_id
    FROM assets a
    LEFT JOIN categories c ON a.category_id = c.id
    LEFT JOIN assignments asn ON asn.asset_id = a.id
        AND (asn.returned_date IS NULL OR asn.returned_date = '')
    LEFT JOIN employees e ON e.id = asn.employee_id
    WHERE (:status = "" OR a.status = :status)
      AND (:category = "" OR c.name = :category)
      AND (:search = "" OR a.name LIKE :searchLike
           OR a.asset_tag LIKE :searchLike2)
    ORDER BY a.created_at DESC
)";

const QString AssetService::SQL_GET_BY_ID = R"(
    SELECT a.*, c.name AS category_name,
           COALESCE(e.full_name, 'Unassigned') AS assigned_to_name,
           asn.employee_id AS assigned_employee_id
    FROM assets a
    LEFT JOIN categories c ON a.category_id = c.id
    LEFT JOIN assignments asn ON asn.asset_id = a.id
        AND (asn.returned_date IS NULL OR asn.returned_date = '')
    LEFT JOIN employees e ON e.id = asn.employee_id
    WHERE a.id = :id
)";

const QString AssetService::SQL_INSERT = R"(
    INSERT INTO assets
        (asset_tag, name, description, category_id, purchase_date,
         purchase_price, vendor, warranty_expiry, status, location,
         image_path, notes, created_at, updated_at)
    VALUES
        (:asset_tag, :name, :description, :category_id, :purchase_date,
         :purchase_price, :vendor, :warranty_expiry, :status, :location,
         :image_path, :notes, datetime('now'), datetime('now'))
)";

const QString AssetService::SQL_UPDATE_STATUS = R"(
    UPDATE assets SET status = :status, updated_at = datetime('now')
    WHERE id = :id
)";

const QString AssetService::SQL_SUMMARY = R"(
    SELECT
        COUNT(*) AS total,
        SUM(CASE WHEN status="active" THEN 1 ELSE 0 END) AS active,
        SUM(CASE WHEN status="assigned" THEN 1 ELSE 0 END) AS assigned,
        SUM(CASE WHEN status="maintenance" THEN 1 ELSE 0 END) AS maintenance,
        SUM(CASE WHEN status="retired" THEN 1 ELSE 0 END) AS retired
    FROM assets
)";
QList<Asset> AssetService::getAll(const QString& statusFilter,
                                  const QString& categoryFilter,
                                  const QString& search) {
    auto q = Database::instance().prepare(SQL_GET_ALL);
    q.bindValue(":status",      statusFilter);
    q.bindValue(":category",    categoryFilter);
    q.bindValue(":search",      search);
    q.bindValue(":searchLike",  "%" + search + "%");
    q.bindValue(":searchLike2", "%" + search + "%");
    
    if (!q.exec()) {
        qWarning() << "AssetService::getAll failed:" << q.lastError().text();
        return {};
    }
    QList<Asset> results;
    while (q.next()) results.append(rowToAsset(q));
    return results;
}

std::optional<Asset> AssetService::getById(int id) {
    auto q = Database::instance().prepare(SQL_GET_BY_ID);
    q.bindValue(":id", id);
    if (!q.exec() || !q.next()) return std::nullopt;
    return rowToAsset(q);
}

int AssetService::create(const Asset& a) {
    auto q = Database::instance().prepare(SQL_INSERT);
    q.bindValue(":asset_tag",      a.asset_tag);
    q.bindValue(":name",           a.name);
    q.bindValue(":description",    a.description);
    q.bindValue(":category_id",    a.category_id);
    q.bindValue(":purchase_date",  a.purchase_date);
    q.bindValue(":purchase_price", a.purchase_price);
    q.bindValue(":vendor",         a.vendor);
    q.bindValue(":warranty_expiry",a.warranty_expiry);
    q.bindValue(":status",         statusToString(a.status));
    q.bindValue(":location",       a.location);
    q.bindValue(":image_path",     a.image_path);
    q.bindValue(":notes",          a.notes);
    qDebug() << "DEBUG create() SQL:" << q.lastQuery();
    qDebug() << "DEBUG create() bound values:" << q.boundValues();
    if (!q.exec()) {
        const QString dbErr = q.lastError().text();
        qWarning() << "AssetService::create failed:" << dbErr;
        // Surface a human-readable reason instead of raw Qt error text
        if (dbErr.contains("UNIQUE constraint failed: assets.asset_tag"))
            m_lastError = "An asset with this tag already exists. "
                          "Please change the Asset Tag and try again.";
        else if (dbErr.contains("NOT NULL constraint"))
            m_lastError = "A required field is missing. "
                          "Please fill in all starred (*) fields.";
        else
            m_lastError = "Failed to save asset. Please try again.";
        return -1;
    }
    return q.lastInsertId().toInt();
}

bool AssetService::updateStatus(int id, AssetStatus status) {
    auto q = Database::instance().prepare(SQL_UPDATE_STATUS);
    q.bindValue(":status", statusToString(status));
    q.bindValue(":id", id);
    return q.exec();
}

DashboardSummary AssetService::getSummary() {
    DashboardSummary summary;
    auto q = Database::instance().prepare(SQL_SUMMARY);
    if (q.exec() && q.next()) {
        summary.total       = q.value("total").toInt();
        summary.active      = q.value("active").toInt();
        summary.assigned    = q.value("assigned").toInt();
        summary.maintenance = q.value("maintenance").toInt();
        summary.retired     = q.value("retired").toInt();
    }
    return summary;
}

Asset AssetService::rowToAsset(const QSqlQuery& q) {
    Asset a;
    a.id             = q.value("id").toInt();
    a.asset_tag      = q.value("asset_tag").toString();
    a.name           = q.value("name").toString();
    a.description    = q.value("description").toString();
    a.category_id    = q.value("category_id").toInt();
    a.category_name  = q.value("category_name").toString();
    a.purchase_date  = q.value("purchase_date").toString();
    a.purchase_price = q.value("purchase_price").toDouble();
    a.vendor         = q.value("vendor").toString();
    a.warranty_expiry= q.value("warranty_expiry").toString();
    a.status         = statusFromString(q.value("status").toString());
    a.location       = q.value("location").toString();
    a.image_path     = q.value("image_path").toString();
    a.notes          = q.value("notes").toString();
    a.created_at     = q.value("created_at").toString();
    a.updated_at     = q.value("updated_at").toString();
    a.assigned_to_name = q.value("assigned_to_name").toString();
    a.assigned_employee_id = q.value("assigned_employee_id").toInt();
    return a;
}
bool AssetService::update(const Asset& asset) {
    static const QString SQL =
        "UPDATE assets SET "
        "  asset_tag=:tag, name=:name, category_id=:catId, "
        "  purchase_date=:pd, purchase_price=:pp, vendor=:vendor, "
        "  warranty_expiry=:we, status=:status, location=:loc, "
        "  notes=:notes, image_path=:img, "
        "  updated_at=datetime('now') "
        "WHERE id=:id";
    auto q = Database::instance().prepare(SQL);
    q.bindValue(":tag",        asset.asset_tag);
    q.bindValue(":name",       asset.name);
    q.bindValue(":catId",      asset.category_id);
    q.bindValue(":pd",         asset.purchase_date);
    q.bindValue(":pp",         asset.purchase_price);
    q.bindValue(":vendor",     asset.vendor);
    q.bindValue(":we",         asset.warranty_expiry);
    q.bindValue(":status",     statusToString(asset.status));
    q.bindValue(":loc",        asset.location);
    q.bindValue(":notes",      asset.notes);
    q.bindValue(":img",        asset.image_path);
    q.bindValue(":id",         asset.id);
    if (!q.exec()) {
        qWarning() << "AssetService::update failed:" << q.lastError().text();
        return false;
    }
    return q.numRowsAffected() > 0;
}


QList<AssetService::Suggestion> AssetService::searchSuggestions(
    const QString& term, int limit)
{
    QList<Suggestion> results;
    if (term.trimmed().isEmpty()) return results;

    QString like = "%" + term + "%";
    QSqlQuery q;
    q.prepare(R"(
        SELECT name AS text, 'Asset' AS category FROM assets
        WHERE name LIKE :t1
        UNION
        SELECT asset_tag, 'Tag' FROM assets
        WHERE asset_tag LIKE :t2
        UNION
        SELECT c.name, 'Category' FROM categories c
        WHERE c.name LIKE :t3
        UNION
        SELECT e.full_name, 'Employee' FROM employees e
        WHERE e.full_name LIKE :t4
        LIMIT :lim
    )");
    q.bindValue(":t1", like);
    q.bindValue(":t2", like);
    q.bindValue(":t3", like);
    q.bindValue(":t4", like);
    q.bindValue(":lim", limit);

    if (q.exec()) {
        while (q.next()) {
            Suggestion s;
            s.text     = q.value("text").toString();
            s.category = q.value("category").toString();
            results.append(s);
        }
    } else {
        qWarning() << "searchSuggestions failed:" << q.lastError().text();
    }
    return results;
}

bool AssetService::retire(int id)
{
    QSqlQuery q;
    q.prepare(
        "UPDATE assets SET status = 'retired', "
        "updated_at = datetime('now') WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec()) {
        qWarning() << "AssetService::retire failed:" << q.lastError().text();
        return false;
    }
    return true;
}

bool AssetService::remove(int id)
{
    // Hard delete. The assets table has no ON DELETE CASCADE, so any
    // existing assignment or maintenance history must be cleared first
    // or this will fail on the foreign key constraint.
    QSqlQuery cleanupAssignments;
    cleanupAssignments.prepare("DELETE FROM assignments WHERE asset_id = :id");
    cleanupAssignments.bindValue(":id", id);
    if (!cleanupAssignments.exec()) {
        qWarning() << "AssetService::remove (assignments cleanup) failed:"
                   << cleanupAssignments.lastError().text();
        return false;
    }

    QSqlQuery cleanupMaintenance;
    cleanupMaintenance.prepare("DELETE FROM maintenance_logs WHERE asset_id = :id");
    cleanupMaintenance.bindValue(":id", id);
    if (!cleanupMaintenance.exec()) {
        qWarning() << "AssetService::remove (maintenance cleanup) failed:"
                   << cleanupMaintenance.lastError().text();
        return false;
    }

    QSqlQuery q;
    q.prepare("DELETE FROM assets WHERE id = :id");
    q.bindValue(":id", id);
    if (!q.exec()) {
        qWarning() << "AssetService::remove failed:" << q.lastError().text();
        return false;
    }
    return q.numRowsAffected() > 0;
}
