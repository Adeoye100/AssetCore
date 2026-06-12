#include "MainWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("AssetCore");
    setMinimumSize(1280, 768);
    setupLayout();
    setupConnections();
    applyStyleSheet();
}

void MainWindow::setupLayout() {
    auto* central = new QWidget(this);
    setCentralWidget(central);
    
    auto* mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Left: Sidebar (240px, collapses to 64px)
    m_sidebar = new Sidebar(this);
    m_sidebar->setFixedWidth(240);
    
    // Right: vertical stack of TopBar + page content
    auto* rightLayout = new QVBoxLayout();
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);
    
    m_topBar = new TopBar(this);
    m_topBar->setFixedHeight(56);
    
    // Page stack — index matches sidebar nav order
    m_stack = new QStackedWidget(this);
    m_dashboard   = new DashboardPage(m_stack);
    m_assetList   = new AssetListPage(m_stack);
    m_assetDetail = new AssetDetailPage(m_stack);
    m_assignments = new AssignmentPage(m_stack);
    m_maintenance = new MaintenancePage(m_stack);
    m_reports     = new ReportsPage(m_stack);
    
    m_stack->addWidget(m_dashboard);    // index 0
    m_stack->addWidget(m_assetList);    // index 1
    m_stack->addWidget(m_assetDetail);  // index 2 — not in sidebar
    m_stack->addWidget(m_assignments);  // index 3
    m_stack->addWidget(m_maintenance);  // index 4
    m_stack->addWidget(m_reports);      // index 5
    
    rightLayout->addWidget(m_topBar);
    rightLayout->addWidget(m_stack);
    
    auto* rightWidget = new QWidget();
    rightWidget->setLayout(rightLayout);
    
    mainLayout->addWidget(m_sidebar);
    mainLayout->addWidget(rightWidget, 1);
    
    // Show dashboard first
    m_stack->setCurrentIndex(0);
}

void MainWindow::setupConnections() {
    // Sidebar nav item clicked → switch page
    connect(m_sidebar, &Sidebar::navItemSelected,
            this, &MainWindow::onNavChanged);
    
    // Asset row clicked in list → show detail
    connect(m_assetList, &AssetListPage::assetSelected,
            this, &MainWindow::onAssetSelected);
    
    // Back button on detail page → return to list
    connect(m_assetDetail, &AssetDetailPage::backRequested,
            this, &MainWindow::onBackToList);
    
    // TopBar search → filter asset list
    connect(m_topBar, &TopBar::searchTextChanged,
            m_assetList, &AssetListPage::onSearchChanged);
}

void MainWindow::onNavChanged(int pageIndex) {
    // Sidebar indices 0-4 map to stack pages 0,1,3,4,5
    static const QList<int> pageMap = {0, 1, 3, 4, 5};
    if (pageIndex < pageMap.size())
        m_stack->setCurrentIndex(pageMap[pageIndex]);
}

void MainWindow::onAssetSelected(int assetId) {
    m_assetDetail->loadAsset(assetId);
    m_stack->setCurrentIndex(2);
}

void MainWindow::onBackToList() {
    m_stack->setCurrentIndex(1);
    m_assetList->refresh();
}

void MainWindow::applyStyleSheet() {
    // Load QSS from Qt resources
    QFile f(":/styles/app.qss");
    if (f.open(QIODevice::ReadOnly | QIODevice::Text))
        setStyleSheet(QTextStream(&f).readAll());
}