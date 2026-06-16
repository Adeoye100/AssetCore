//   ✏️   sidebar.cpp  →  Sidebar.h  ➜  sidebar.h
// #include "Sidebar.h"

// NavItem::NavItem(const QString& iconPath, const QString& label,
//                  int index, QWidget* parent)
//     : QPushButton(parent), m_index(index) {
//     setText("  " + label);
//     setIcon(QIcon(iconPath));
//     setIconSize({20, 20});
//     setFlat(true);
//     setCursor(Qt::PointingHandCursor);
//     setFixedHeight(44);
//     setStyleSheet("text-align: left; padding-left: 20px;");
// }

// void NavItem::setActive(bool active) {
//     setProperty("active", active);
//     style()->unpolish(this);
//     style()->polish(this);
// }

// Sidebar::Sidebar(QWidget* parent) : QWidget(parent) {
//     auto* layout = new QVBoxLayout(this);
//     layout->setContentsMargins(0, 0, 0, 0);
//     layout->setSpacing(4);
    
//     // Logo
//     auto* logo = new QLabel("  AssetCore", this);
//     logo->setFixedHeight(64);
//     logo->setStyleSheet(
//         "font-family: 'EB Garamond'; font-size: 20px;"
//         "color: #9FE870; padding-left: 20px;"
//         "border-bottom: 1px solid rgba(159,232,112,0.15);"
//         );
//     layout->addWidget(logo);
//     layout->addSpacing(8);
    
//     // Nav items — icons loaded from Qt resource system
//     struct NavDef { QString icon; QString label; };
//     const QList<NavDef> defs = {
//                                 {":/icons/layout-dashboard.svg", "Dashboard"},
//                                 {":/icons/package.svg",           "Assets"},
//                                 {":/icons/user-check.svg",         "Assignments"},
//                                 {":/icons/wrench.svg",             "Maintenance"},
//                                 {":/icons/bar-chart-3.svg",        "Reports"},
//                                 };
    
//     for (int i = 0; i < defs.size(); ++i) {
//         auto* item = new NavItem(defs[i].icon, defs[i].label, i, this);
//         connect(item, &QPushButton::clicked, this, [this, i]() {
//             setActiveIndex(i);
//             emit navItemSelected(i);
//         });
//         m_items.append(item);
//         layout->addWidget(item);
//     }
    
//     layout->addStretch();
//     setActiveIndex(0);
// }

// void Sidebar::setActiveIndex(int index) {
//     m_activeIndex = index;
//     for (auto* item : m_items)
//         item->setActive(item->index() == index);
#include "Sidebar.h"
#include <QVBoxLayout>
#include <QFont>

// ============================================================
//  NavItem implementation
// ============================================================
NavItem::NavItem(const QString& icon, const QString& label,
                 int index, QWidget* parent)
    : QWidget(parent), m_index(index)
{
    setFixedHeight(48);
    setCursor(Qt::PointingHandCursor);

    auto* hl = new QHBoxLayout(this);
    hl->setContentsMargins(16, 0, 16, 0);
    hl->setSpacing(12);

    m_iconLabel = new QLabel(icon, this);
    m_iconLabel->setFixedWidth(20);
    m_iconLabel->setAlignment(Qt::AlignCenter);

    m_textLabel = new QLabel(label, this);
    m_textLabel->setStyleSheet("font-size: 13px;");

    hl->addWidget(m_iconLabel);
    hl->addWidget(m_textLabel, 1);

    updateStyle();
}

void NavItem::setActive(bool active)
{
    m_active = active;
    updateStyle();
}

void NavItem::updateStyle()
{
    if (m_active) {
        setStyleSheet(
            "background: rgba(159,232,112,0.12);"
            "border-left: 3px solid #9FE870;"
            "border-radius: 4px;");
        m_iconLabel->setStyleSheet("color: #9FE870;");
        m_textLabel->setStyleSheet(
            "color: #9FE870; font-size: 13px; font-weight: 500;");
    } else {
        setStyleSheet("background: transparent; border-left: 3px solid transparent;");
        m_iconLabel->setStyleSheet("color: #A8AEA8;");
        m_textLabel->setStyleSheet("color: #A8AEA8; font-size: 13px;");
    }
}

void NavItem::mousePressEvent(QMouseEvent*)
{
    emit clicked(m_index);
}

void NavItem::enterEvent(QEnterEvent*)
{
    if (!m_active)
        setStyleSheet("background: rgba(159,232,112,0.06);"
                      "border-left: 3px solid transparent;");
}

void NavItem::leaveEvent(QEvent*)
{
    updateStyle();
}

// ============================================================
//  Sidebar implementation
// ============================================================
Sidebar::Sidebar(QWidget* parent) : QWidget(parent)
{
    setupUi();
}

void Sidebar::setupUi()
{
    setObjectName("Sidebar");
    setFixedWidth(220);

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(12, 0, 12, 24);
    m_layout->setSpacing(4);

    // Logo / brand
    m_logo = new QLabel("AssetCore", this);
    QFont logoFont("EB Garamond");
    logoFont.setPointSize(18);
    m_logo->setFont(logoFont);
    m_logo->setStyleSheet("color: #9FE870; padding: 24px 8px 20px 8px;");
    m_layout->addWidget(m_logo);

    // Nav items -- order matches QStackedWidget index in MainWindow
    addNavItem("O", "Dashboard",   0);
    addNavItem("A", "Assets",      1);
    addNavItem("L", "Assignments", 2);
    addNavItem("M", "Maintenance", 3);
    addNavItem("R", "Reports",     4);

    m_layout->addStretch();

    // Set first item active on launch
    if (!m_items.isEmpty())
        m_items.first()->setActive(true);
}

void Sidebar::addNavItem(const QString& icon,
                         const QString& label, int index)
{
    auto* item = new NavItem(icon, label, index, this);
    connect(item, &NavItem::clicked, this, [this](int idx) {
        setActiveIndex(idx);
        emit pageChanged(idx);
    });
    m_layout->addWidget(item);
    m_items.append(item);
}

void Sidebar::setActiveIndex(int index)
{
    for (auto* item : m_items)
        item->setActive(item->pageIndex() == index);
}