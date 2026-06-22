#include "dashboardpage.h"
#include <QScrollArea>
#include "../assets/assetformdialog.h"

#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QPalette>
#include <QMouseEvent>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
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
#include <QDebug>
#include <utility>

#include <QtCharts/QChart>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QLegend>

// ---------------------------------------------------------------------------
const QColor DashboardPage::ColorSidebar     = QColor(0x16, 0x33, 0x00);
const QColor DashboardPage::ColorAccent      = QColor(0x9F, 0xE8, 0x70);
const QColor DashboardPage::ColorSurfaceDark = QColor(0x2A, 0x2C, 0x2A);
const QColor DashboardPage::ColorSurfaceCard = QColor(0x3D, 0x3F, 0x3D);
const QColor DashboardPage::ColorTextPrimary = QColor(0xF5, 0xF5, 0xF5);
const QColor DashboardPage::ColorTextMuted   = QColor(0x9A, 0x9C, 0x9A);
const QColor DashboardPage::ColorMaintenance = QColor(0xE8, 0xC8, 0x70);
const QColor DashboardPage::ColorAssigned    = QColor(0x7F, 0xB2, 0xE8);
const QColor DashboardPage::ColorRetired     = QColor(0x9A, 0x9C, 0x9A);

// ---------------------------------------------------------------------------
// ChartWidget — bar chart, unchanged
// ---------------------------------------------------------------------------
DashboardPage::ChartWidget::ChartWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(320);
}

void DashboardPage::ChartWidget::setData(const QVector<QPair<QString,qint64>> &data)
{
    chartData = data;
    update();
}

void DashboardPage::ChartWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    if (chartData.isEmpty()) return;

    const int width  = this->width();
    const int height = this->height();
    const int barCount = chartData.size();

    qint64 maxValue = 0;
    for (const auto &p : std::as_const(chartData))
        maxValue = qMax(maxValue, p.second);
    if (maxValue == 0) return;

    // Pick a "nice" step so gridlines never repeat the same rounded label
    // twice, scaled for dollar totals that can run from single digits
    // into the millions.
    auto niceStep = [](qint64 maxVal) -> qint64 {
        if (maxVal <= 5)        return 1;
        if (maxVal <= 10)       return 2;
        if (maxVal <= 25)       return 5;
        if (maxVal <= 50)       return 10;
        if (maxVal <= 250)      return 50;
        if (maxVal <= 2500)     return 500;
        if (maxVal <= 25000)    return 2500;
        if (maxVal <= 250000)   return 25000;
        if (maxVal <= 2500000)  return 250000;
        if (maxVal <= 25000000) return 2500000;
        return 5000000;
    };
    const qint64 step = niceStep(maxValue);
    const qint64 axisMax = ((maxValue + step - 1) / step) * step; // round up to step
    const int gridLines = static_cast<int>(axisMax / step);

    // Dollar-formatted axis labels: $1.2M / $480K / $50 -- never a raw
    // seven-digit number crammed into a narrow chart.
    auto formatCurrency = [](qint64 v) -> QString {
        if (v >= 1000000) {
            const double m = v / 1000000.0;
            return QString("$%1M").arg(m, 0, 'f', (v % 1000000 == 0) ? 0 : 1);
        }
        if (v >= 1000) return QString("$%1K").arg(v / 1000);
        return QString("$%1").arg(v);
    };

    const int barWidth = qMin(width / (barCount * 2), 20);
    const int spacing = (width - barCount * (barWidth * 2)) / barCount;
    const int xStart = spacing;
    const int chartHeight = height - 40;
    const QFont originalFont = painter.font();

    for (int i = 0; i < barCount; ++i) {
        const auto &pair = chartData.at(i);
        const float ratio = axisMax > 0 ? static_cast<float>(pair.second) / axisMax : 0.0f;
        const int barHeight = static_cast<int>(chartHeight * ratio);
        const int xPos = xStart + i * (barWidth * 2 + spacing);
        const int yTop = chartHeight - barHeight;

        const int hue = 90 - (i * 20);
        const QColor barColor = QColor::fromHsvF(qMax(hue, 0) / 360.0, 0.6, 0.9);
        painter.fillRect(xPos, yTop, barWidth, barHeight, barColor);

        // Full category name, never elided -- shrink the font instead of
        // cutting the word off when the column is too narrow for it.
        painter.setPen(DashboardPage::ColorTextMuted);
        const int availableWidth = barWidth + spacing - 4;
        QFont labelFont = originalFont;
        QFontMetrics fm(labelFont);
        while (fm.horizontalAdvance(pair.first) > availableWidth && labelFont.pointSizeF() > 6.0) {
            labelFont.setPointSizeF(labelFont.pointSizeF() - 0.5);
            fm = QFontMetrics(labelFont);
        }
        painter.setFont(labelFont);
        painter.drawText(xPos, height - 4, pair.first);
    }

    painter.setFont(originalFont);
    painter.setPen(DashboardPage::ColorTextMuted);
    for (int i = 0; i <= gridLines; ++i) {
        const qint64 value = i * step;
        const int y = chartHeight - static_cast<int>(chartHeight * (static_cast<float>(value) / axisMax));
        painter.drawLine(0, y, width, y);
        painter.drawText(2, y - 2, formatCurrency(value));
    }
}

// ---------------------------------------------------------------------------
DashboardPage::NotificationBell::NotificationBell(QWidget *parent) : QWidget(parent)
{
    setFixedSize(18, 18);
}

void DashboardPage::NotificationBell::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(QPen(DashboardPage::ColorTextMuted, 1.3));
    painter.setBrush(Qt::NoBrush);

    QPainterPath dome;
    dome.moveTo(4, 11);
    dome.lineTo(4, 7);
    dome.arcTo(QRectF(4, 1, 10, 12), 180, 180);
    dome.lineTo(14, 11);
    painter.drawPath(dome);
    painter.drawLine(QPointF(3, 11), QPointF(15, 11));
    painter.drawEllipse(QPointF(9, 14), 1.3, 1.3);
}

// ---------------------------------------------------------------------------
DashboardPage::DashboardPage(QWidget *parent) : QWidget(parent)
{
    setupUi();
    resize(800, 600);
    refresh();
}

DashboardPage::~DashboardPage() {}

void DashboardPage::refresh()
{
    clearKpiCards();
    populateKpiData();
    populateChart();
    populateStatusDonut();
    populateRecentTable();
}

void DashboardPage::onGenerateReport()
{
    emit reportRequested();
}

void DashboardPage::onAddAsset()
{
    AssetFormDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted)
        refresh();
}

// ---------------------------------------------------------------------------
void DashboardPage::setupUi()
{
    titleLabel = new QLabel(tr("Dashboard Overview"), this);
    titleLabel->setObjectName("titleLabel");
    titleLabel->setStyleSheet(QString(
                                  "font-family: 'EB Garamond', serif; font-size: 22px; color: %1;")
                                  .arg(ColorTextPrimary.name()));

    QHBoxLayout *titleBar = new QHBoxLayout;
    titleBar->addWidget(titleLabel);
    titleBar->addStretch();

    welcomeLabel = new QLabel(tr("WELCOME BACK, OPERATIONS"), this);
    welcomeLabel->setObjectName("welcomeLabel");
    welcomeLabel->setStyleSheet(
        "font-size: 11px; text-transform: uppercase; "
        "letter-spacing: 1px; color: #9FE870;");
    welcomeSubtitle = new QLabel(tr("Here is the current status of global company assets."), this);
    welcomeSubtitle->setStyleSheet("font-size: 13px; color: #9A9C9A;");

    welcomeContainer = new QWidget(this);
    QVBoxLayout *welcomeLayout = new QVBoxLayout(welcomeContainer);
    welcomeLayout->setContentsMargins(0, 0, 0, 0);
    welcomeLayout->setSpacing(2);
    welcomeLayout->addWidget(welcomeLabel);
    welcomeLayout->addWidget(welcomeSubtitle);

    // generateReportBtn = new QPushButton(tr("GENERATE REPORT"), this);
    // generateReportBtn->setObjectName("generateReportBtn");
    // generateReportBtn->setCursor(Qt::PointingHandCursor);
    // generateReportBtn->setStyleSheet(
    //     "border: 1px solid #5A8A40; background: transparent; color: #5A8A40; "
    //     "padding: 6px 12px; border-radius: 4px;");
    // connect(generateReportBtn, &QPushButton::clicked, this, &DashboardPage::onGenerateReport);

    addAssetBtn = new QPushButton(tr("+ ADD NEW ASSET"), this);
    addAssetBtn->setObjectName("addAssetBtn");
    addAssetBtn->setCursor(Qt::PointingHandCursor);
    addAssetBtn->setStyleSheet(
        "background-color: #9FE870; color: #000000; border-radius: 50px; "
        "padding: 6px 12px; font-weight: bold; font-size: 12px;");
    connect(addAssetBtn, &QPushButton::clicked, this, &DashboardPage::onAddAsset);

    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->setSpacing(8);
    // generateReportBtn is currently disabled — only add if non-null
    if (generateReportBtn)
        buttonsLayout->addWidget(generateReportBtn);
    buttonsLayout->addWidget(addAssetBtn);

    QHBoxLayout *welcomeRow = new QHBoxLayout;
    welcomeRow->addWidget(welcomeContainer);
    welcomeRow->addStretch();
    welcomeRow->addLayout(buttonsLayout);

    kpiContainer = new QWidget(this);
    kpiLayout = new QHBoxLayout(kpiContainer);
    kpiLayout->setContentsMargins(0, 0, 0, 0);
    kpiLayout->setSpacing(12);

    // ---- Chart row: bar chart (left, wider) + donut chart (right) ----------
    QHBoxLayout *chartRow = new QHBoxLayout;
    chartRow->setSpacing(12);

    QFrame *chartCard = new QFrame(this);
    chartCard->setStyleSheet(
        "background-color:#3D3F3D; border:1px solid #4A4C4A; border-radius:8px;");
    QVBoxLayout *chartCardLayout = new QVBoxLayout(chartCard);
    chartCardLayout->setContentsMargins(16, 16, 16, 16);
    QLabel *chartTitle = new QLabel(tr("ASSET VALUE DISTRIBUTION"), chartCard);
    chartTitle->setStyleSheet(
        "font-size: 11px; font-weight: bold; color: #9FE870; "
        "text-transform: uppercase; letter-spacing: 1px;");
    chartCardLayout->addWidget(chartTitle);
    chartWidget = new ChartWidget(chartCard);
    chartCardLayout->addWidget(chartWidget);

    QFrame *donutCard = new QFrame(this);
    donutCard->setStyleSheet(
        "background-color:#3D3F3D; border:1px solid #4A4C4A; border-radius:8px;");
    donutCard->setMinimumWidth(280);
    QVBoxLayout *donutCardLayout = new QVBoxLayout(donutCard);
    donutCardLayout->setContentsMargins(16, 16, 16, 16);
    QLabel *donutTitle = new QLabel(tr("ASSET STATUS BREAKDOWN"), donutCard);
    donutTitle->setStyleSheet(
        "font-size: 11px; font-weight: bold; color: #9FE870; "
        "text-transform: uppercase; letter-spacing: 1px;");
    donutCardLayout->addWidget(donutTitle);

    auto *chart = new QChart();
    chart->setBackgroundVisible(false);
    chart->setMargins(QMargins(0, 0, 0, 0));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignRight);
    chart->legend()->setLabelColor(ColorTextMuted);
    chart->legend()->setFont(QFont("", 9));

    statusPieSeries = new QPieSeries();
    statusPieSeries->setHoleSize(0.55);
    chart->addSeries(statusPieSeries);
    chart->setAnimationOptions(QChart::SeriesAnimations);

    statusDonutView = new QChartView(chart, donutCard);
    statusDonutView->setRenderHint(QPainter::Antialiasing);
    statusDonutView->setStyleSheet("background: transparent;");
    statusDonutView->setMinimumHeight(320);
    donutCardLayout->addWidget(statusDonutView);

    chartRow->addWidget(chartCard, 3);
    chartRow->addWidget(donutCard, 2);

    // ---------- Recent Assets Card ----------
    QFrame *recentCard = new QFrame(this);
    recentCard->setStyleSheet(
        "background-color:#3D3F3D; border:1px solid #4A4C4A; border-radius:8px;");
    QVBoxLayout *recentCardLayout = new QVBoxLayout(recentCard);
    recentCardLayout->setContentsMargins(16, 16, 16, 16);

    QHBoxLayout *recentHeader = new QHBoxLayout;
    QLabel *recentTitle = new QLabel(tr("RECENT ASSETS"), recentCard);
    recentTitle->setStyleSheet(
        "font-size: 11px; font-weight: bold; color: #9FE870; "
        "text-transform: uppercase; letter-spacing: 1px;");
    QLabel *viewAllLink = new QLabel(QString("<a href='#' style='color:#9FE870;'>%1</a>")
                                         .arg(tr("VIEW ALL")), recentCard);
    viewAllLink->setStyleSheet("font-size: 11px;");
    recentHeader->addWidget(recentTitle);
    recentHeader->addStretch();
    recentHeader->addWidget(viewAllLink);
    recentCardLayout->addLayout(recentHeader);

    recentTable = new QTableWidget(0, 4, recentCard);
    recentTable->setHorizontalHeaderLabels(
        QStringList() << tr("ASSET ID") << tr("TYPE") << tr("ASSIGNEE") << tr("STATUS"));
    recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    recentTable->setAlternatingRowColors(true);
    recentTable->setStyleSheet(
        "QTableWidget { gridline-color: #4A4C4A; background-color: #2A2C2A; "
        "selection-background-color: #5A8A40; border: none; }");
    recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    recentTable->verticalHeader()->hide();
    recentCardLayout->addWidget(recentTable);

    // ---------- Scrollable content wrap ----------
    QWidget *scrollContent = new QWidget;
    scrollContent->setObjectName("dashboardScrollContent");
    QVBoxLayout *mainLayout = new QVBoxLayout(scrollContent);
    mainLayout->addLayout(titleBar);
    mainLayout->addLayout(welcomeRow);
    mainLayout->addWidget(kpiContainer);
    mainLayout->addLayout(chartRow);
    mainLayout->addWidget(recentCard);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    scrollContent->setStyleSheet(QString("#dashboardScrollContent { background-color: %1; }")
                                      .arg(ColorSurfaceDark.name()));

    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidget(scrollContent);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setStyleSheet("QScrollArea { background: transparent; border: none; }");
    scrollArea->viewport()->setStyleSheet("background: transparent;");

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scrollArea);

    QPalette pal;
    pal.setColor(QPalette::Window, ColorSurfaceDark);
    setPalette(pal);
    setAutoFillBackground(true);
}

// ---------------------------------------------------------------------------
void DashboardPage::createKpiCard(const QString &label, int value, const QString &status,
                                  const QColor &textColor, const QString &trendText)
{
    QFrame *frame = new QFrame(this);
    frame->setObjectName("kpiFrame");
    frame->setStyleSheet(
        "QFrame#kpiFrame { background-color:#3D3F3D; border:1px solid #4A4C4A; "
        "border-radius:8px; padding:20px; } "
        "QFrame#kpiFrame:hover { background-color:#454745; border-color:#5A8A40; }");
    frame->setCursor(Qt::PointingHandCursor);
    frame->setProperty("status", status);

    QVBoxLayout *lay = new QVBoxLayout(frame);
    lay->setSpacing(4);
    lay->setAlignment(Qt::AlignTop);

    QHBoxLayout *topRow = new QHBoxLayout;
    QLabel *lbl = new QLabel(label, frame);
    lbl->setStyleSheet(
        "font-size: 11px; color: #9A9C9A; text-transform: uppercase; letter-spacing: 1px;");
    QLabel *swatch = new QLabel(frame);
    swatch->setFixedSize(8, 8);
    swatch->setStyleSheet(QString("background-color:%1; border-radius:4px;")
                              .arg(textColor.name()));
    topRow->addWidget(lbl);
    topRow->addStretch();
    topRow->addWidget(swatch);
    lay->addLayout(topRow);

    QLabel *num = new QLabel(QString::number(value), frame);
    num->setStyleSheet(QString(
                           "font-family:'EB Garamond', serif; font-size:28px; font-weight:bold; color:%1;")
                           .arg(textColor.name()));
    lay->addWidget(num);

    QLabel *trend = new QLabel(trendText, frame);
    trend->setStyleSheet("font-size: 11px; color: #9A9C9A;");
    lay->addWidget(trend);

    lay->addStretch();
    kpiLayout->addWidget(frame);
    frame->installEventFilter(this);
}

// ---------------------------------------------------------------------------
QLabel *DashboardPage::createStatusPill(const QString &status)
{
    const QString s = status.toLower();
    QString bg, fg;

    if (s == "active" || s == "available")    { bg = "#27392B"; fg = "#9FE870"; }
    else if (s == "assigned")                 { bg = "#22324A"; fg = "#7FB2E8"; }
    else if (s == "maintenance")              { bg = "#3F361F"; fg = "#E8C870"; }
    else if (s == "repair" || s == "overdue") { bg = "#3F2222"; fg = "#E89090"; }
    else                                       { bg = "#333533"; fg = "#9A9C9A"; }

    QLabel *pill = new QLabel(status.isEmpty() ? tr("UNKNOWN") : status.toUpper());
    pill->setAlignment(Qt::AlignCenter);
    pill->setStyleSheet(QString(
                            "background-color:%1; color:%2; border-radius:8px; "
                            "padding:2px 10px; font-size:11px; font-weight:bold;")
                            .arg(bg, fg));
    return pill;
}

// ---------------------------------------------------------------------------
void DashboardPage::clearKpiCards()
{
    QLayoutItem *item;
    while ((item = kpiLayout->takeAt(0))) {
        delete item->widget();
        delete item;
    }
}

// ---------------------------------------------------------------------------
void DashboardPage::populateKpiData()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);

    int total = 0, assigned = 0, maintenance = 0, available = 0, categoryCount = 0;

    if (q.exec("SELECT COUNT(*) FROM assets") && q.next())
        total = q.value(0).toInt();
    else
        qWarning() << "populateKpiData: total query failed:" << q.lastError().text();

    if (q.exec("SELECT COUNT(*) FROM assets WHERE status = 'assigned'") && q.next())
        assigned = q.value(0).toInt();

    if (q.exec("SELECT COUNT(*) FROM assets WHERE status = 'maintenance'") && q.next())
        maintenance = q.value(0).toInt();

    if (q.exec("SELECT COUNT(*) FROM assets WHERE status = 'active'") && q.next())
        available = q.value(0).toInt();

    if (q.exec("SELECT COUNT(DISTINCT category_id) FROM assets") && q.next())
        categoryCount = q.value(0).toInt();

    const int utilization = total > 0 ? (assigned * 100) / total : 0;

    createKpiCard(tr("TOTAL ASSETS"), total, "total", ColorAccent,
                  tr("Across %1 categories").arg(categoryCount));
    createKpiCard(tr("ASSIGNED"), assigned, "assigned", ColorAccent,
                  tr("%1% utilization rate").arg(utilization));
    createKpiCard(tr("IN MAINTENANCE"), maintenance, "maintenance", ColorMaintenance,
                  tr("Active maintenance items"));
    createKpiCard(tr("AVAILABLE"), available, "active", ColorAccent,
                  tr("Ready for assignment"));
}

// ---------------------------------------------------------------------------
void DashboardPage::populateChart()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);
    const QString sql =
        "SELECT c.name AS category_name, SUM(a.purchase_price) AS total "
        "FROM assets a "
        "JOIN categories c ON c.id = a.category_id "
        "GROUP BY c.name ORDER BY total DESC LIMIT 5";

    if (!q.exec(sql)) {
        qWarning() << "populateChart: query failed:" << q.lastError().text();
        chartWidget->setData({});
        return;
    }

    QVector<QPair<QString, qint64>> data;
    while (q.next())
        data.append({q.value(0).toString(), q.value(1).toLongLong()});
    qDebug() << "populateChart: rows =" << data.size()
             << "chartWidget visible =" << (chartWidget ? chartWidget->isVisible() : false)
             << "chartWidget ptr =" << chartWidget;
    chartWidget->setData(data);
}

// ---------------------------------------------------------------------------
// NEW: status-breakdown donut chart
// ---------------------------------------------------------------------------
void DashboardPage::populateStatusDonut()
{
    if (!statusPieSeries) return;
    statusPieSeries->clear();

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);
    const QString sql = "SELECT status, COUNT(*) AS cnt FROM assets GROUP BY status";

    if (!q.exec(sql)) {
        qWarning() << "populateStatusDonut: query failed:" << q.lastError().text();
        return;
    }

    static const QHash<QString, QColor> statusColors = {
                                                        {"active",      ColorAccent},
                                                        {"assigned",    ColorAssigned},
                                                        {"maintenance", ColorMaintenance},
                                                        {"retired",     ColorRetired},
                                                        };

    while (q.next()) {
        const QString status = q.value(0).toString();
        const int count = q.value(1).toInt();
        if (count <= 0) continue;

        QPieSlice *slice = statusPieSeries->append(
            QString("%1 (%2)").arg(status.isEmpty() ? "Unknown" : status.toUpper()).arg(count),
            count);

        const QColor color = statusColors.value(status.toLower(), ColorTextMuted);
        slice->setColor(color);
        slice->setBorderColor(ColorSurfaceCard);
        slice->setBorderWidth(2);
        slice->setLabelVisible(false);
    }
}

// ---------------------------------------------------------------------------
void DashboardPage::populateRecentTable()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q(db);
    const QString sql =
        "SELECT a.asset_tag, a.name, "
        "       COALESCE(e.full_name, 'Unassigned') AS assigned_to_name, "
        "       a.status "
        "FROM assets a "
        "LEFT JOIN assignments asg ON asg.asset_id = a.id "
        "                          AND asg.returned_date IS NULL "
        "LEFT JOIN employees e ON e.id = asg.employee_id "
        "ORDER BY a.updated_at DESC LIMIT 5";

    if (!q.exec(sql)) {
        qWarning() << "populateRecentTable: query failed:" << q.lastError().text();
        recentTable->setRowCount(0);
        return;
    }

    recentTable->setRowCount(0);
    while (q.next()) {
        const int rowIdx = recentTable->rowCount();
        recentTable->insertRow(rowIdx);

        recentTable->setItem(rowIdx, 0, new QTableWidgetItem(q.value(0).toString()));
        recentTable->setItem(rowIdx, 1, new QTableWidgetItem(q.value(1).toString()));

        const QString assignee = q.value(2).toString();
        QTableWidgetItem *assigneeItem =
            new QTableWidgetItem(assignee.isEmpty() ? tr("Unassigned") : assignee);
        if (assignee.isEmpty())
            assigneeItem->setForeground(ColorTextMuted);
        recentTable->setItem(rowIdx, 2, assigneeItem);

        recentTable->setCellWidget(rowIdx, 3, createStatusPill(q.value(3).toString()));
    }

    recentTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    int tableHeight = recentTable->horizontalHeader()->height() + 4;
    for (int r = 0; r < recentTable->rowCount(); ++r)
        tableHeight += recentTable->rowHeight(r);
    recentTable->setMinimumHeight(tableHeight);
    recentTable->setMaximumHeight(tableHeight);
}

// ---------------------------------------------------------------------------
bool DashboardPage::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress && obj->isWidgetType()) {
        QWidget *w = static_cast<QWidget*>(obj);
        if (w->property("status").isValid()) {
            emit kpiClicked(w->property("status").toString());
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}