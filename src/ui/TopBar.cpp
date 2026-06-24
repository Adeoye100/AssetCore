#include "TopBar.h"
#include "components/SearchDropdown.h"
#include "components/IconHelper.h"
#include "../services/AssetService.h"
#include "../core/AppSettings.h"
#include "../core/Session.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTimer>
#include <QEvent>
#include <QMouseEvent>
#include <QCursor>
#include <QPushButton>
#include <QApplication>
#include <QFile>

TopBar::TopBar(QWidget* parent) : QWidget(parent)
{
    setObjectName("TopBar");
    setFixedHeight(56);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(24, 0, 24, 0);
    layout->setSpacing(16);

    m_pageTitle = new QLabel("Dashboard", this);
    m_pageTitle->setObjectName("PageTitle");
    m_pageTitle->setStyleSheet("color:#F5F5F5; font-size:16px;");

    m_searchInput = new QLineEdit(this);
    m_searchInput->setObjectName("SearchInput");
    m_searchInput->setPlaceholderText("Search assets...");
    m_searchInput->setFixedWidth(280);
    m_searchInput->setFixedHeight(34);

    m_userBadge = new QLabel("", this);
    m_userBadge->setFixedSize(32, 32);
    m_userBadge->setAlignment(Qt::AlignCenter);
    m_userBadge->setStyleSheet(
        "background-color:#9FE870; color:#0D1A08;"
        "border-radius:16px; font-weight:bold; font-size:12px;");
    m_userBadge->setCursor(Qt::PointingHandCursor);
    m_userBadge->installEventFilter(this);

    m_themeBtn = new QPushButton(this);
    m_themeBtn->setFixedSize(20, 20);
    m_themeBtn->setObjectName("ThemeToggleButton");
    m_themeBtn->setCursor(Qt::PointingHandCursor);
    m_themeBtn->setStyleSheet(
        "QPushButton#ThemeToggleButton {"
        "  background: transparent; border: none; padding: 0; }"
        "QPushButton#ThemeToggleButton:hover { opacity: 0.8; }");
    
    updateBadgeInitials();
    updateThemeIcon();

    connect(m_themeBtn, &QPushButton::clicked, this, &TopBar::onThemeToggleClicked);

    auto* userArea = new QVBoxLayout();
    userArea->setSpacing(2);
    userArea->setContentsMargins(0, 4, 0, 4);
    userArea->addWidget(m_userBadge, 0, Qt::AlignCenter);
    userArea->addWidget(m_themeBtn, 0, Qt::AlignCenter);

    layout->addWidget(m_pageTitle);
    layout->addStretch();
    layout->addWidget(m_searchInput);
    layout->addLayout(userArea);

    m_debounceTimer = new QTimer(this);
    m_debounceTimer->setSingleShot(true);
    m_debounceTimer->setInterval(250);
    connect(m_debounceTimer, &QTimer::timeout,
            this, &TopBar::onDebounceTimeout);

    m_dropdown = new SearchDropdown(this);
    connect(m_dropdown, &SearchDropdown::suggestionChosen,
            this, [this](const QString& term) {
                m_searchInput->setText(term);
                emit searchSuggestionChosen(term);
            });

    connect(m_searchInput, &QLineEdit::textChanged,
            this, &TopBar::searchTextChanged);
    connect(m_searchInput, &QLineEdit::textEdited,
            this, &TopBar::onTextEdited);
    connect(m_searchInput, &QLineEdit::returnPressed,
            this, [this]() {
                QString term = m_searchInput->text().trimmed();
                if (!term.isEmpty()) {
                    AppSettings::instance().addRecentSearch(term);
                    emit searchSuggestionChosen(term);
                    m_dropdown->hideDropdown();
                }
            });
}

void TopBar::setPageTitle(const QString& title)
{
    m_pageTitle->setText(title);
}

void TopBar::updateBadgeInitials()
{
    QString initials;
    // Live session is the source of truth — AppSettings is the fallback
    // for runs where no login gate exists (e.g. debug without auth).
    const auto& user = Session::instance().current();
    if (user.isValid()) {
        initials = user.initials();
    } else {
        auto& s = AppSettings::instance();
        const QString first = s.profileFirstName().trimmed();
        const QString last  = s.profileLastName().trimmed();
        if (!first.isEmpty()) initials += first.at(0).toUpper();
        if (!last.isEmpty())  initials += last.at(0).toUpper();
    }
    if (initials.isEmpty()) initials = "AD";
    m_userBadge->setText(initials.left(2));
}

bool TopBar::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == m_userBadge && event->type() == QEvent::MouseButtonPress) {
        auto* me = static_cast<QMouseEvent*>(event);
        if (me->button() == Qt::LeftButton)
            emit profileClicked();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}

void TopBar::onTextEdited(const QString&)
{
    m_debounceTimer->start();
}

void TopBar::onDebounceTimeout()
{
    QString term = m_searchInput->text().trimmed();

    if (term.isEmpty()) {
        auto recents = AppSettings::instance().recentSearches();
        if (recents.isEmpty()) {
            m_dropdown->hideDropdown();
            return;
        }
        m_dropdown->positionBelow(m_searchInput);
        m_dropdown->showRecent(recents);
        return;
    }

    AssetService svc;
    auto suggestions = svc.searchSuggestions(term, 8);

    QList<SearchMatch> matches;
    for (const auto& s : suggestions)
        matches.append({s.text, s.category, s.text});

    m_dropdown->positionBelow(m_searchInput);
    m_dropdown->showMatches(matches);
}

void TopBar::onThemeToggleClicked()
{
    QString current = AppSettings::instance().theme();
    QString next = (current == "light") ? "dark" : "light";
    
    AppSettings::instance().setTheme(next);
    
    // Apply theme globally
    const QString qssPath = (next == "dark") ? ":/styles/dark.qss" : ":/styles/light.qss";
    QFile f(qssPath);
    if (f.open(QFile::ReadOnly)) {
        qApp->setStyleSheet(QString::fromUtf8(f.readAll()));
        f.close();
    }
    
    updateThemeIcon();
    emit themeToggled(next);
}

void TopBar::updateThemeIcon()
{
    QString current = AppSettings::instance().theme();
    if (current.isEmpty()) current = "dark";
    
    // Use moon for dark theme (to switch to light) and sun for light theme (to switch to dark)
    // Or just show current theme status. Let's show the icon of the theme it WILL switch to, or current?
    // Usually, toggle buttons show the target state or a symbolic icon.
    // Let's use sun.svg for light and moon.svg for dark.
    if (current == "light") {
        m_themeBtn->setIcon(AssetIcon::icon(":/icons/sun.svg", 16));
    } else {
        m_themeBtn->setIcon(AssetIcon::icon(":/icons/moon.svg", 16));
    }
}
