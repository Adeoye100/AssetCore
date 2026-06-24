#include "MainWindow.h"
#include "TopBar.h"
#include "Sidebar.h"
#include "dashboard/dashboardpage.h"
#include "assets/assetlistpage.h"
#include "assignments/AssignmentPage.h"
#include "maintenance/MaintenancePage.h"
#include "reports/ReportsPage.h"
#include "settings/SettingsPage.h"
#include "dialogs/AboutDialog.h"
#include "components/IconHelper.h"
#include "../core/AppSettings.h"
#include "auth/LoginWindow.h"
#include "../services/AuthService.h"
#include "../core/Session.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QCursor>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("AssetCore™");
    setMinimumSize(1100, 700);
    resize(1280, 800);

    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    m_sidebar = new Sidebar(this);

    auto* rightCol = new QVBoxLayout();
    rightCol->setContentsMargins(0, 0, 0, 0);
    rightCol->setSpacing(0);

    m_topBar          = new TopBar(this);
    m_stack           = new QStackedWidget(this);
    m_dashboardPage   = new DashboardPage(this);
    m_assetListPage   = new AssetListPage(this);
    m_assignmentPage  = new AssignmentPage(this);
    m_maintenancePage = new MaintenancePage(this);
    m_reportsPage     = new ReportsPage(this);
    m_settingsPage    = new SettingsPage(this);

    m_stack->addWidget(m_dashboardPage);   // index 0
    m_stack->addWidget(m_assetListPage);   // index 1
    m_stack->addWidget(m_assignmentPage);  // index 2
    m_stack->addWidget(m_maintenancePage); // index 3
    m_stack->addWidget(m_reportsPage);     // index 4
    m_stack->addWidget(m_settingsPage);    // index 5

    rightCol->addWidget(m_topBar);
    rightCol->addWidget(m_stack, 1);
    root->addWidget(m_sidebar);
    root->addLayout(rightCol, 1);

    setupConnections();

    int last = AppSettings::instance().lastPageIndex();
    m_stack->setCurrentIndex(last);
    m_sidebar->setActiveIndex(last);
}

MainWindow::~MainWindow() {}

void MainWindow::setupConnections()
{
    connect(m_sidebar, &Sidebar::pageChanged, this, &MainWindow::onPageChanged);
    connect(m_topBar, &TopBar::searchTextChanged, this, &MainWindow::onSearchChanged);
    connect(m_topBar, &TopBar::searchSuggestionChosen, this, [this](const QString& term) {
        m_sidebar->setActiveIndex(1);
        onPageChanged(1);
        m_assetListPage->filterByText(term);
    });
    connect(m_dashboardPage, &DashboardPage::kpiClicked, this, &MainWindow::onKpiClicked);
    connect(m_topBar, &TopBar::profileClicked, this, &MainWindow::onProfileClicked);
    connect(m_topBar, &TopBar::themeToggled, this, [this](const QString& theme) {
        if (m_settingsPage) {
            // Force SettingsPage to refresh its theme tiles if it's currently loaded
            m_settingsPage->applyTheme(theme);
        }
    });
}

void MainWindow::onPageChanged(int index)
{
    static const QStringList titles = {
        "Dashboard","Assets","Assignments","Maintenance","Reports","Settings"
    };
    
    int prevIndex = m_stack->currentIndex();
    m_stack->setCurrentIndex(index);
    m_topBar->setPageTitle(titles.value(index, "AssetCore™"));
    AppSettings::instance().setLastPageIndex(index);

    // Wire: call m_topBar->updateBadgeInitials() when leaving Settings (index 5)
    if (prevIndex == 5 && index != 5) {
        m_topBar->updateBadgeInitials();
    }
    
    switch (index) {
        case 0: m_dashboardPage->refresh();   break;
        case 1: m_assetListPage->refresh();   break;
        case 2: m_assignmentPage->refresh();  break;
        case 3: m_maintenancePage->refresh(); break;
        case 4: m_reportsPage->refresh();     break;
        case 5: /* SettingsPage is self-contained, no refresh needed */ break;
        default: break;
    }
}

void MainWindow::onSearchChanged(const QString& text)
{
    if (m_stack->currentIndex() == 1)
        m_assetListPage->filterByText(text);
}

void MainWindow::onProfileClicked()
{
    QMenu menu(this);
    menu.setObjectName("ProfileMenu");

    // Identity header — reads live Session, not stale QSettings
    const auto& user = Session::instance().current();
    const QString name = user.isValid() ? user.fullName.toUpper()
                        : "USER ACCOUNT";
    QAction* nameAct = menu.addAction(name.trimmed().isEmpty() ? "USER ACCOUNT" : name.trimmed());
    nameAct->setEnabled(false);
    if (user.isValid() && !user.role.isEmpty()) {
        QAction* roleAct = menu.addAction(user.role.toUpper());
        roleAct->setEnabled(false);
    }
    menu.addSeparator();

    QAction* settingsAct = menu.addAction("Settings");
    settingsAct->setIcon(AssetIcon::icon(":/icons/settings.svg", 16));
    QAction* aboutAct = menu.addAction("About AssetCore");
    aboutAct->setIcon(AssetIcon::icon(":/icons/alert-triangle.svg", 16));
    menu.addSeparator();
    QAction* signOutAct = menu.addAction("Sign Out");
    signOutAct->setIcon(AssetIcon::icon(":/icons/x.svg", 16));

    connect(settingsAct, &QAction::triggered, this, [this]() {
        m_sidebar->setActiveIndex(5);
        onPageChanged(5);
    });
    connect(aboutAct, &QAction::triggered, this, [this]() {
        AboutDialog dlg(this); dlg.exec();
    });
    connect(signOutAct, &QAction::triggered, this, [this]() {
        AuthService::logout();   // clears Session singleton
        hide();
        LoginWindow login;
        if (login.exec() == QDialog::Accepted) {
            // New user may have different initials — refresh badge
            m_topBar->updateBadgeInitials();
            m_dashboardPage->refresh();
            m_stack->setCurrentIndex(0);
            m_sidebar->setActiveIndex(0);
            show();
        } else {
            QApplication::quit();
        }
    });

    const QPoint pos = m_topBar->mapToGlobal(
        QPoint(m_topBar->width() - 210, m_topBar->height()));
    menu.exec(pos);
}

void MainWindow::onKpiClicked(const QString& filterId)
{
    // 1. Visually update the sidebar highlight
    m_sidebar->setActiveIndex(1);
    
    // 2. FORCE the page routing (switch stack, update title, execute page refresh)
    onPageChanged(1);
    
    // 3. Apply the specific SQL filter to the master table model
    m_assetListPage->filterByStatus(filterId);
}
