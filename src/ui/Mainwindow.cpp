#include "mainwindow.h"
#include "TopBar.h"
#include "Sidebar.h"
#include "../core/AppSettings.h"
#include "../ui/dashboard/dashboardpage.h"
#include "../ui/assets/assetlistpage.h"
#include "../ui/assignments/AssignmentPage.h"
#include "../ui/maintenance/MaintenancePage.h"
#include "../ui/reports/ReportsPage.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("AssetCore");
    setMinimumSize(1100, 700);
    resize(1280, 800);

    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // Sidebar navigation
    m_sidebar = new Sidebar(this);

    // Right column: TopBar + page stack
    auto* rightCol = new QVBoxLayout();
    rightCol->setContentsMargins(0, 0, 0, 0);
    rightCol->setSpacing(0);

    m_topBar = new TopBar(this);

    m_stack = new QStackedWidget(this);
    m_dashboardPage   = new DashboardPage(this);
    m_assetListPage   = new AssetListPage(this);
    m_assignmentPage  = new AssignmentPage(this);
    m_maintenancePage = new MaintenancePage(this);
    m_reportsPage     = new ReportsPage(this);

    m_stack->addWidget(m_dashboardPage);    // index 0
    m_stack->addWidget(m_assetListPage);    // index 1
    m_stack->addWidget(m_assignmentPage);   // index 2
    m_stack->addWidget(m_maintenancePage);  // index 3
    m_stack->addWidget(m_reportsPage);      // index 4

    rightCol->addWidget(m_topBar);
    rightCol->addWidget(m_stack, 1);

    rootLayout->addWidget(m_sidebar);
    rootLayout->addLayout(rightCol, 1);

    setupConnections();

    // Restore last active page
    int lastPage = AppSettings::instance().lastPageIndex();
    m_stack->setCurrentIndex(lastPage);
    m_sidebar->setActiveIndex(lastPage);
}

MainWindow::~MainWindow() {}

void MainWindow::setupConnections()
{
    connect(m_sidebar, &Sidebar::pageChanged,
            this, &MainWindow::onPageChanged);

    connect(m_topBar, &TopBar::searchTextChanged,
            this, &MainWindow::onSearchChanged);
}

void MainWindow::onPageChanged(int index)
{
    static const QStringList titles = {
        "Dashboard", "Assets", "Assignments",
        "Maintenance", "Reports"
    };
    m_stack->setCurrentIndex(index);
    m_topBar->setPageTitle(titles.value(index, "AssetCore"));
    AppSettings::instance().setLastPageIndex(index);

    // Refresh the page we are switching to
    switch (index) {
    case 0: m_dashboardPage->refresh();   break;
    case 1: m_assetListPage->refresh();   break;
    case 2: m_assignmentPage->refresh();  break;
    case 3: m_maintenancePage->refresh(); break;
    case 4: m_reportsPage->refresh();     break;
    default: break;
    }
}

void MainWindow::onSearchChanged(const QString& text)
{
    // Only asset list supports live search for now
    if (m_stack->currentIndex() == 1)
        m_assetListPage->filterByText(text);
}