#include "TopBar.h"
#include <QHBoxLayout>

TopBar::TopBar(QWidget* parent) : QWidget(parent)
{
    setObjectName("TopBar");
    setFixedHeight(56);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(24, 0, 24, 0);
    layout->setSpacing(16);

    m_pageTitle = new QLabel("Dashboard", this);
    m_pageTitle->setStyleSheet("color:#F5F5F5; font-size:16px;");

    m_searchInput = new QLineEdit(this);
    m_searchInput->setPlaceholderText("Search assets...");
    m_searchInput->setFixedWidth(280);
    m_searchInput->setFixedHeight(34);

    m_userBadge = new QLabel("AD", this);
    m_userBadge->setFixedSize(32, 32);
    m_userBadge->setAlignment(Qt::AlignCenter);
    m_userBadge->setStyleSheet(
        "background-color:#9FE870; color:#0D1A08;"
        "border-radius:16px; font-weight:bold; font-size:12px;");

    layout->addWidget(m_pageTitle);
    layout->addStretch();
    layout->addWidget(m_searchInput);
    layout->addWidget(m_userBadge);

    connect(m_searchInput, &QLineEdit::textChanged,
            this, &TopBar::searchTextChanged);
}

void TopBar::setPageTitle(const QString& title)
{
    m_pageTitle->setText(title);
}
