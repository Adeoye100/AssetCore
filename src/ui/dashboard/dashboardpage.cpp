#include "dashboardpage.h"

DashboardPage::ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent)
{
}

void DashboardPage::ChartWidget::setData(const QVector<QPair<QString,int>> &data)
{
    chartData = data;
    update();
}

DashboardPage::~DashboardPage()
{
}
const QColor DashboardPage::ColorTextMuted = QColor(0x9A,0x9C,0x9A);
const QColor DashboardPage::ColorTextPrimary = QColor(0xF5,0xF5,0xF5);
const QColor DashboardPage::ColorSurfaceCard = QColor(0x3D,0x3F,0x3D);
const QColor DashboardPage::ColorAccent = QColor(0x9F,0xE8,0x70);
const QColor DashboardPage::ColorMaintenance = QColor(0xE8,0xC8,0x70);
const QColor DashboardPage::ColorSurfaceDark = QColor(0x2A,0x2C,0x2A);
const QColor DashboardPage::ColorSidebar = QColor(0x16,0x33,0x00);
#include <QPainter>
#include <QBrush>
#include <QPalette>
#include <QMouseEvent>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QDateTime>
#include <QPalette>
#include <QDebug>

DashboardPage::DashboardPage(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    resize(800, 600);
    refresh();
}

// ---------------------------------------------------------------------------
// Public slot
// ---------------------------------------------------------------------------
void DashboardPage::refresh()
{
    // Delete existing KPI cards
    QLayoutItem *item;
    while ((item = kpiLayout->takeAt(0))) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }
    populateKpiData();
    populateChart();
    populateActivity();
    populateRecentTable();
}

// ---------------------------------------------------------------------------
// Slots
// ---------------------------------------------------------------------------
void DashboardPage::onGenerateReport()
{
    // Placeholder – real implementation handled elsewhere
}

void DashboardPage::onAddAsset()
{
    // Placeholder – real implementation handled elsewhere
    // Example: emit some signal to open AssetFormDialog, then call refresh()
    // refresh();
}

// ---------------------------------------------------------------------------
// UI Construction
// ---------------------------------------------------------------------------
void DashboardPage::setupUi()
{
    // ---------- Title Bar ----------
    titleLabel = new QLabel(tr("Dashboard Overview"), this);
    titleLabel->setObjectName("titleLabel");
    titleLabel->setStyleSheet(
        "font-family: 'EB Garamond', serif; font-size: 22px; color: #F5F5F5;");
    // Search line
    searchLineEdit = new QLineEdit(this);
    searchLineEdit->setPlaceholderText(tr("Search assets..."));
    // Bell icon placeholder
    QLabel *bellLabel = new QLabel(this);
    bellLabel->setText("🔔"); bellLabel->setStyleSheet("font-size:16px;");
    // Avatar placeholder
    QLabel *avatarLabel = new QLabel(this);
    avatarLabel->setAlignment(Qt::AlignCenter);
    avatarLabel->setStyleSheet(
        "background-color: #2A2C2A; border-radius: 9px; padding: 4px;");
    QLabel *avatarInitials = new QLabel("AD", this);
    avatarInitials->setAlignment(Qt::AlignCenter);
    avatarInitials->setStyleSheet(
        "font-family: 'EB Garamond', serif; font-size: 10px; color: #F5F5F5;");
    // Assemble right side
    QWidget *searchContainer = new QWidget(this);
    QHBoxLayout *searchLayout = new QHBoxLayout(searchContainer);
    searchLayout->addWidget(searchLineEdit);
    searchLayout->addWidget(bellLabel);
    // No need to add searchContainer to its own layout

    // Avatar layout
    QHBoxLayout *avatarLayout = new QHBoxLayout;
    avatarLayout->addWidget(avatarInitials);
    avatarLabel->setLayout(avatarLayout);

    // Assemble right side container
    QHBoxLayout *rightSide = new QHBoxLayout;
    rightSide->addWidget(searchLineEdit);
    rightSide->addWidget(bellLabel);
    rightSide->addSpacing(8);
    rightSide->addWidget(avatarLabel);

    // Title bar layout
    QHBoxLayout *titleBar = new QHBoxLayout;
    titleBar->addWidget(titleLabel);
    titleBar->addStretch();
    titleBar->addLayout(rightSide);

    // ---------- Welcome Row ----------
    welcomeLabel = new QLabel(tr("WELCOME BACK, OPERATIONS"), this);
    welcomeLabel->setObjectName("welcomeLabel");
    welcomeLabel->setStyleSheet(
        "font-family: system sans-serif; font-size: 11px; text-transform: uppercase; "
        "letter-spacing: 1px; color: #9FE870;");
    welcomeSubtitle = new QLabel(tr("Here is the current status of global company assets."), this);
    welcomeSubtitle->setStyleSheet(
        "font-size: 13px; color: #9A9C9A;");

    QWidget *welcomeContainer = new QWidget(this);
    QVBoxLayout *welcomeLayout = new QVBoxLayout(welcomeContainer);
    welcomeLayout->addWidget(welcomeLabel);
    welcomeLayout->addWidget(welcomeSubtitle);
    welcomeLayout->setSpacing(2);

    // Buttons
    generateReportBtn = new QPushButton(tr("GENERATE REPORT"), this);
    generateReportBtn->setObjectName("generateReportBtn");
    generateReportBtn->setStyleSheet(
        "border: 1px solid #5A8A40; background: transparent; color: #5A8A40; "
        "padding: 4px 8px;");
    connect(generateReportBtn, &QPushButton::clicked, this, &DashboardPage::onGenerateReport);

    addAssetBtn = new QPushButton(tr("+ ADD NEW ASSET"), this);
    addAssetBtn->setObjectName("addAssetBtn");
    addAssetBtn->setStyleSheet(
        "background-color: #9FE870; color: #000000; border-radius: 4px; "
        "padding: 4px 8px; font-weight: bold;");
    connect(addAssetBtn, &QPushButton::clicked, this, &DashboardPage::onAddAsset);

    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(generateReportBtn);
    buttonsLayout->addWidget(addAssetBtn);
    buttonsLayout->setSpacing(8);

    // ---------- KPI Row ----------
    kpiContainer = new QWidget(this);
    kpiLayout = new QHBoxLayout(kpiContainer);
    kpiLayout->setSpacing(12);
    // create four KPI cards (initially empty)
    createKpiCard(QString(), 0, "", ColorAccent);
    createKpiCard(QString(), 0, "", ColorAccent);
    createKpiCard(QString(), 0, "", ColorAccent);
    createKpiCard(QString(), 0, "", ColorAccent);
    // Connect click signals
    for (int i = 0; i < kpiLayout->count(); ++i) {
        QWidget *w = kpiLayout->itemAt(i)->widget();
        w->installEventFilter(this);
        w->setProperty("status", QVariant::fromValue(w->property("status").toString()));
    }

    // ---------- Two-Column Row ----------
    QWidget *twoColumnContainer = new QWidget(this);
    QHBoxLayout *twoColumnLayout = new QHBoxLayout(twoColumnContainer);
    twoColumnLayout->setSpacing(12);
    twoColumnLayout->setContentsMargins(0, 0, 0, 0);

    // Left: Chart
    chartWidget = new ChartWidget(this);
    chartWidget->setMinimumHeight(200);
    twoColumnLayout->addWidget(chartWidget, 3); // weight ~60%

    // Right: Activity
    QWidget *activityContainer = new QWidget(this);
    QVBoxLayout *activityLayout = new QVBoxLayout(activityContainer);
    activityLayout->setSpacing(6);
    activityLayout->setContentsMargins(0, 0, 0, 0);
    activityLayout->addWidget(new QLabel(tr("Activity"), this));
    QLabel *seeAllLink = new QLabel(tr("SEE ALL"), this);
    seeAllLink->setStyleSheet("color: #9FE870; text-decoration: underline;");
    activityLayout->addWidget(seeAllLink);
    activityLayout->addWidget(new QLabel(tr("Recent entries will appear here"), this));
    twoColumnLayout->addWidget(activityContainer, 2); // weight ~40%

    // ---------- Recent Assets Table ----------
    QWidget *recentContainer = new QWidget(this);
    QVBoxLayout *recentLayout = new QVBoxLayout(recentContainer);
    recentTable = new QTableWidget(0, 4, this);
    recentTable->setHorizontalHeaderLabels(
        QStringList() << tr("ASSET ID") << tr("TYPE") << tr("ASSIGNEE") << tr("STATUS"));
    recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    recentTable->setAlternatingRowColors(true);
    recentTable->setStyleSheet(
        "gridline-color: #4A4C4A; background-color: #2A2C2A; "
        "selection-background-color: #5A8A40;");
    recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recentTable->verticalHeader()->hide();
    recentLayout->addWidget(recentTable);
    QLabel *viewAllLink = new QLabel(tr("VIEW ALL"), this);
    viewAllLink->setStyleSheet("color: #9FE870; text-decoration: underline;");
    recentLayout->addWidget(viewAllLink, 0, Qt::AlignRight);

    // ---------- Main Layout ----------
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(titleBar);
    mainLayout->addWidget(welcomeContainer);
    mainLayout->addWidget(kpiContainer);
    mainLayout->addWidget(twoColumnContainer);
    mainLayout->addWidget(recentContainer);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // Apply dark palette
    QPalette pal;
    pal.setColor(QPalette::Window, ColorSurfaceDark);
    setPalette(pal);
    setAutoFillBackground(true);
}

// ---------------------------------------------------------------------------
// Helper: create a KPI card
// ---------------------------------------------------------------------------
void DashboardPage::createKpiCard(const QString &label, int value, const QString &status,
                                 const QColor &textColor)
{
    QFrame *frame = new QFrame(this);
    frame->setObjectName("kpiFrame");
    frame->setStyleSheet(
        "background-color: #3D3F3D; border: 1px solid #4A4C4A; border-radius: 8px; "
        "padding: 20px;");
    QVBoxLayout *lay = new QVBoxLayout(frame);
    lay->setSpacing(4);
    lay->setAlignment(Qt::AlignTop);

    // Small uppercase label
    QLabel *lbl = new QLabel(label, this);
    lbl->setObjectName(QString("%1Label").arg(status));
    lbl->setStyleSheet(QString("font-size: 11px; color: #9A9C9A; text-transform: uppercase;"));
    lay->addWidget(lbl);

    // Large bold number
    QLabel *num = new QLabel(QString::number(value), this);
    num->setObjectName(QString("%1Number").arg(status));
    num->setStyleSheet(QString("font-size: 28px; font-weight: bold; color: %1;")
                       .arg(textColor.name()));
    lay->addWidget(num);

    // Small trend text at bottom
    QLabel *trend = new QLabel(tr("trend / context"), this);
    trend->setStyleSheet(QString("font-size: 11px; color: #9A9C9A;"));
    trend->setAlignment(Qt::AlignCenter);
    lay->addWidget(trend);

    // Store status name for click handling
    frame->setProperty("status", QVariant::fromValue(status));
    frame->setCursor(Qt::PointingHandCursor);
    frame->setStyleSheet(frame->styleSheet() + QString("hover { background-color: #5A6058; }"));
    lay->addStretch();
    kpiLayout->addWidget(frame);
}

// ---------------------------------------------------------------------------
// Populate KPI data from SQLite
// ---------------------------------------------------------------------------
void DashboardPage::populateKpiData()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);

    // TOTAL ASSETS
    q.exec("SELECT COUNT(*) FROM assets");
    if (q.next()) createKpiCard(tr("TOTAL ASSETS"), q.value(0).toInt(), "total", ColorAccent);
    q.finish();

    // ASSIGNED
    q.exec("SELECT COUNT(*) FROM assets WHERE status = 'assigned'");
    if (q.next()) createKpiCard(tr("ASSIGNED"), q.value(0).toInt(), "assigned", ColorAccent);
    q.finish();

    // IN MAINTENANCE
    q.exec("SELECT COUNT(*) FROM assets WHERE status = 'maintenance'");
    if (q.next()) createKpiCard(tr("IN MAINTENANCE"), q.value(0).toInt(), "maintenance", ColorAccent);
    q.finish();

    // AVAILABLE
    q.exec("SELECT COUNT(*) FROM assets WHERE status = 'active'");
    if (q.next()) createKpiCard(tr("AVAILABLE"), q.value(0).toInt(), "active", ColorAccent);
    q.finish();
}

// ---------------------------------------------------------------------------
// Chart Widget - pure QPainter bar chart
// ---------------------------------------------------------------------------
void DashboardPage::ChartWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (chartData.isEmpty())
        return;

    int width = this->width();
    int height = this->height();
    int barCount = chartData.size();
    int maxValue = 0;
    for (const auto &p : chartData)
        maxValue = qMax(maxValue, p.second);
    if (maxValue == 0)
        return;

    // Determine bar width & spacing
    int barWidth = qMin(width / (barCount * 2), 20);
    int spacing = (width - barCount * (barWidth * 2)) / barCount;
    int xStart = spacing;

    // Render bars
    for (int i = 0; i < barCount; ++i) {
        const auto &pair = chartData[i];
        float ratio = static_cast<float>(pair.second) / maxValue;
        int barHeight = height - 40;
        int yPos = height - barHeight;

        // Simple gradient based on index
        int hue = 90 - (i * 20);
        QColor barColor = QColor::fromHsvF(hue / 360.0, 0.6, 0.9);
        painter.fillRect(xStart + i * (barWidth * 2 + spacing), yPos, barWidth, barHeight,
                         barColor);

        // Category label below bar
        QString cat = pair.first;
        painter.setPen(DashboardPage::ColorTextMuted);
        painter.drawText(xStart + i * (barWidth * 2 + spacing), height - 4, cat);
    }

    // Y-axis gridlines (4-5)
        painter.setPen(DashboardPage::ColorTextMuted);
    int yStep = height / 5;
    for (int i = 0; i <= 5; ++i) {
        int y = height - i * yStep;
        painter.drawLine(0, y, width, y);
        QString val = QString::number(maxValue * (i / 5.0), 'f', 0);
        painter.drawText(2, y + 3, val);
    }
}

// ---------------------------------------------------------------------------
// Populate chart data (top 5 categories) – placeholder query
// ---------------------------------------------------------------------------
void DashboardPage::populateChart()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);
    q.exec(
        "SELECT category, SUM(purchase_price) AS total FROM assets GROUP BY category "
        "ORDER BY total DESC LIMIT 5");
    QVector<QPair<QString, int>> data;
    while (q.next()) {
        data.append({q.value(0).toString(), q.value(1).toInt()});
    }
    chartWidget->setData(data);
}

// ---------------------------------------------------------------------------
// Populate Activity feed (recent entries)
// ---------------------------------------------------------------------------
void DashboardPage::populateActivity()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);
    // UNION of three recent tables – using LIMIT 5 for each then combine
    QString sql = QString(
        "SELECT 'add' AS type, asset_id, created_at FROM assets ORDER BY created_at DESC LIMIT 5 "
        "UNION ALL "
        "SELECT 'reassign' AS type, asset_id, assigned_date FROM assignments ORDER BY assigned_date DESC LIMIT 5 "
        "UNION ALL "
        "SELECT 'maintenance' AS type, asset_id, reported_date FROM maintenance_logs ORDER BY reported_date DESC LIMIT 5 "
        "ORDER BY datetime DESC LIMIT 5");
    q.exec(sql);
    int row = 0;
    while (q.next() && row < 5) {
        QString type = q.value(0).toString();
        QString descr = QString("%1 %2").arg(type, q.value(1).toString());
        QString timestamp = q.value(2).toString();
        // Human‑readable relative time placeholder
        QString relTime = tr("%1 %2 ago").arg(timestamp);
        QString icon;
        QColor dotColor;
        if (type == "add") {
            icon = u8"\\u25CF";
            dotColor = ColorAccent;
        } else if (type == "reassign") {
            icon = u8"\\u25CF";
            dotColor = QColor(0, 0, 255); // blue placeholder
        } else if (type == "maintenance") {
            icon = u8"\\u25CF";
            dotColor = QColor(255, 165, 0); // amber placeholder
        } else {
            icon = u8"\\u26A0"; // alert
            dotColor = QColor(255, 0, 0);
        }
        QString line = QString("%1 %2 (%3)").arg(icon).arg(descr).arg(relTime);
        QLabel *item = new QLabel(line, this);
        item->setStyleSheet(QString("color: #F5F5F5;"));
        activityLayout->addWidget(item);
        ++row;
    }
}

// ---------------------------------------------------------------------------
// Populate Recent Assets table
// ---------------------------------------------------------------------------
void DashboardPage::populateRecentTable()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);
    q.exec(
        "SELECT asset_id, type, assignee, status FROM assets ORDER BY updated_at DESC LIMIT 5");
    recentTable->setRowCount(0);
    while (q.next()) {
        int rowIdx = recentTable->rowCount();
        recentTable->insertRow(rowIdx);
        for (int col = 0; col < 4; ++col) {
            QString txt;
            if (col == 0) txt = q.value(0).toString();
            else if (col == 1) txt = q.value(1).toString();
            else if (col == 2) txt = q.value(2).toString();
            else {
                QString s = q.value(3).toString();
                txt = s;
                QBrush brush;
                if (s == "active") brush = QBrush(ColorAccent.darker(150));
                else if (s == "assigned") brush = QBrush(QColor(0, 0, 255));
                else if (s == "maintenance") brush = QBrush(QColor(255, 165, 0));
                else brush = QBrush(QColor(255, 0, 0));
                recentTable->item(rowIdx, col)->setBackground(brush);
            }
            QTableWidgetItem *it = new QTableWidgetItem(txt);
            recentTable->setItem(rowIdx, col, it);
        }
    }
    recentTable->setAlternatingRowColors(true);
    recentTable->setStyleSheet(
        "selection-background-color: #5A8A40;");
}

// ---------------------------------------------------------------------------
// Mouse event handling for KPI cards
// ---------------------------------------------------------------------------
bool DashboardPage::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress && obj->isWidgetType()) {
        QWidget *w = static_cast<QWidget*>(obj);
        if (w->property("status").isValid()) {
            QString status = w->property("status").toString();
            emit kpiClicked(status);
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}