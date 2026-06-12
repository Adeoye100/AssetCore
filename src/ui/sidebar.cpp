#include "Sidebar.h"

NavItem::NavItem(const QString& iconPath, const QString& label,
                 int index, QWidget* parent)
    : QPushButton(parent), m_index(index) {
    setText("  " + label);
    setIcon(QIcon(iconPath));
    setIconSize({20, 20});
    setFlat(true);
    setCursor(Qt::PointingHandCursor);
    setFixedHeight(44);
    setStyleSheet("text-align: left; padding-left: 20px;");
}

void NavItem::setActive(bool active) {
    setProperty("active", active);
    style()->unpolish(this);
    style()->polish(this);
}

Sidebar::Sidebar(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    
    // Logo
    auto* logo = new QLabel("  AssetCore", this);
    logo->setFixedHeight(64);
    logo->setStyleSheet(
        "font-family: 'EB Garamond'; font-size: 20px;"
        "color: #9FE870; padding-left: 20px;"
        "border-bottom: 1px solid rgba(159,232,112,0.15);"
        );
    layout->addWidget(logo);
    layout->addSpacing(8);
    
    // Nav items — icons loaded from Qt resource system
    struct NavDef { QString icon; QString label; };
    const QList<NavDef> defs = {
                                {":/icons/layout-dashboard.svg", "Dashboard"},
                                {":/icons/package.svg",           "Assets"},
                                {":/icons/user-check.svg",         "Assignments"},
                                {":/icons/wrench.svg",             "Maintenance"},
                                {":/icons/bar-chart-3.svg",        "Reports"},
                                };
    
    for (int i = 0; i < defs.size(); ++i) {
        auto* item = new NavItem(defs[i].icon, defs[i].label, i, this);
        connect(item, &QPushButton::clicked, this, [this, i]() {
            setActiveIndex(i);
            emit navItemSelected(i);
        });
        m_items.append(item);
        layout->addWidget(item);
    }
    
    layout->addStretch();
    setActiveIndex(0);
}

void Sidebar::setActiveIndex(int index) {
    m_activeIndex = index;
    for (auto* item : m_items)
        item->setActive(item->index() == index);
}