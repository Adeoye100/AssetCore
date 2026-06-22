#include "Sidebar.h"
#include "components/IconHelper.h"
#include <QHBoxLayout>
#include <QFont>

NavItem::NavItem(const QString& iconPath, const QString& label,
                 int index, QWidget* parent)
    : QWidget(parent), m_index(index)
{
    setFixedHeight(48);
    setCursor(Qt::PointingHandCursor);
    auto* hl = new QHBoxLayout(this);
    hl->setContentsMargins(16, 0, 16, 0);
    hl->setSpacing(12);
    
    m_iconLabel = AssetIcon::iconLabel(iconPath, 20, this);
    
    m_textLabel = new QLabel(label, this);
    m_textLabel->setStyleSheet("font-size:10px;");
    hl->addWidget(m_iconLabel);
    hl->addWidget(m_textLabel, 1);
    updateStyle();
}

void NavItem::setActive(bool active)
    { m_active = active; updateStyle(); }

void NavItem::updateStyle()
{
    if (m_active) {
        setStyleSheet("background:rgba(159,232,112,0.12);"
                      "border-left:3px solid #9FE870;border-radius:4px;");
        m_iconLabel->setStyleSheet("color:#9FE870;");
        m_textLabel->setStyleSheet("color:#9FE870;font-size:13px;font-weight:500;");
    } else {
        setStyleSheet("background:transparent;"
                      "border-left:3px solid transparent;");
        m_iconLabel->setStyleSheet("color:#A8AEA8;");
        m_textLabel->setStyleSheet("color:#A8AEA8;font-size:13px;");
    }
}

void NavItem::mousePressEvent(QMouseEvent*) { emit clicked(m_index); }
void NavItem::enterEvent(QEnterEvent*)
{
    if (!m_active)
        setStyleSheet("background:rgba(159,232,112,0.06);"
                      "border-left:3px solid transparent;");
}
void NavItem::leaveEvent(QEvent*) { updateStyle(); }

Sidebar::Sidebar(QWidget* parent) : QWidget(parent) { setupUi(); }

void Sidebar::setupUi()
{
    setObjectName("Sidebar");
    setFixedWidth(220);
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(12, 0, 12, 24);
    m_layout->setSpacing(4);
    m_logo = new QLabel("AssetCore™", this);
    QFont f; f.setPointSize(18);
    m_logo->setFont(f);
    m_logo->setStyleSheet("color:#9FE870;padding:24px 8px 20px 8px;");
    m_layout->addWidget(m_logo);
    addNavItem(":/icons/layout-dashboard.svg", "Dashboard",   0);
    addNavItem(":/icons/package.svg", "Assets",      1);
    addNavItem(":/icons/user-check.svg", "Assignments", 2);
    addNavItem(":/icons/wrench.svg", "Maintenance", 3);
    addNavItem(":/icons/bar-chart.svg", "Reports",     4);
    m_layout->addStretch();
    if (!m_items.isEmpty()) m_items.first()->setActive(true);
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
    for (NavItem* item : m_items)
        item->setActive(item->pageIndex() == index);
}
