#pragma once
#include <QString>
#include <QDateTime>
#include <QList>
#include <QPair>


enum class AssetStatus {
    Active,
    Assigned,
    Maintenance,
    Retired
};

inline QString statusToString(AssetStatus s) {
    switch (s) {
    case AssetStatus::Active:      return "active";
    case AssetStatus::Assigned:    return "assigned";
    case AssetStatus::Maintenance: return "maintenance";
    case AssetStatus::Retired:     return "retired";
    }
    return "active";
}

inline AssetStatus statusFromString(const QString& s) {
    if (s == "assigned")    return AssetStatus::Assigned;
    if (s == "maintenance") return AssetStatus::Maintenance;
    if (s == "retired")     return AssetStatus::Retired;
    return AssetStatus::Active;
}

struct Category {
    int id = 0;
    QString name;
    QString description;
    QString created_at;
};

struct Employee {
    int id = 0;
    QString full_name;
    QString email;
    QString department;
    QString position;
    QString phone;
    bool is_active = true;
    QString created_at;
};

struct Asset {
    int id = 0;
    QString asset_tag;
    QString name;
    QString description;
    int category_id = 0;
    QString category_name;  // joined
    QString purchase_date;
    double purchase_price = 0.0;
    QString vendor;
    QString warranty_expiry;
    AssetStatus status = AssetStatus::Active;
    QString location;
    QString image_path;
    QString notes;
    QString created_at;
    QString updated_at;
    // Assignment join fields
    QString assigned_to_name;
    int assigned_employee_id = 0;
};

struct Assignment {
    int id = 0;
    int asset_id = 0;
    int employee_id = 0;
    QString employee_name;
    QString department;
    QString assigned_date;
    QString returned_date;
    QString assigned_by;
    QString notes;
    QString created_at;
};

struct MaintenanceLog {
    int id = 0;
    int asset_id = 0;
    QString reported_date;
    QString resolved_date;
    QString issue_description;
    double cost = 0.0;
    QString technician;
    QString status;  // open | in_progress | resolved
    QString notes;
    QString created_at;
};

struct DashboardSummary {
    int total = 0;
    int active = 0;
    int assigned = 0;
    int maintenance = 0;
    int retired = 0;
    QList<QPair<QString,int>> byCategory;
};
