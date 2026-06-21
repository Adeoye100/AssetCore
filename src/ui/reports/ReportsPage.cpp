#include "ReportsPage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QPainter>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>
#include <QStandardPaths>
#include <QDateTime>

#include <QtCharts/QChart>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QLegend>

// ---------------------------------------------------------------------------
// Style constants — mirrors DashboardPage palette exactly
// ---------------------------------------------------------------------------
const QColor ReportsPage::ColorAccent      = QColor(0x9F, 0xE8, 0x70);
const QColor ReportsPage::ColorSurfaceDark = QColor(0x2A, 0x2C, 0x2A);
const QColor ReportsPage::ColorSurfaceCard = QColor(0x3D, 0x3F, 0x3D);
const QColor ReportsPage::ColorTextPrimary = QColor(0xF5, 0xF5, 0xF5);
const QColor ReportsPage::ColorTextMuted   = QColor(0x9A, 0x9C, 0x9A);
const QColor ReportsPage::ColorMaintenance = QColor(0xE8, 0xC8, 0x70);
const QColor ReportsPage::ColorAssigned    = QColor(0x7F, 0xB2, 0xE8);
const QColor ReportsPage::ColorRetired     = QColor(0x9A, 0x9C, 0x9A);

// ---------------------------------------------------------------------------
// BarChartWidget — same QPainter approach as Dashboard, reused here so
// Reports doesn't depend on DashboardPage's private nested class.
// ---------------------------------------------------------------------------
ReportsPage::BarChartWidget::BarChartWidget(QWidget* parent) : QWidget(parent)
{
    setMinimumHeight(220);
}

void ReportsPage::BarChartWidget::setData(const QVector<QPair<QString,int>>& data)
{
    m_data = data;
    update();
}

void ReportsPage::BarChartWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    if (m_data.isEmpty()) {
        painter.setPen(ReportsPage::ColorTextMuted);
        painter.drawText(rect(), Qt::AlignCenter, tr("No data available"));
        return;
    }

    const int width  = this->width();
    const int height = this->height();
    const int barCount = m_data.size();

    int maxValue = 0;
    for (const auto& p : std::as_const(m_data))
        maxValue = qMax(maxValue, p.second);
    if (maxValue == 0) return;

    // Pick a "nice" integer step so gridlines never repeat the same
    // rounded label twice -- mirrors DashboardPage::ChartWidget's fix.
    auto niceStep = [](int maxVal) -> int {
        if (maxVal <= 5)   return 1;
        if (maxVal <= 10)  return 2;
        if (maxVal <= 25)  return 5;
        if (maxVal <= 50)  return 10;
        if (maxVal <= 250) return 50;
        return 100;
    };
    const int step = niceStep(maxValue);
    const int axisMax = ((maxValue + step - 1) / step) * step;
    const int gridLines = axisMax / step;

    const int barWidth = qMin(width / (barCount * 2), 28);
    const int spacing = (width - barCount * (barWidth * 2)) / barCount;
    const int xStart = spacing;
    const int chartHeight = height - 40;

    for (int i = 0; i < barCount; ++i) {
        const auto& pair = m_data.at(i);
        const float ratio = axisMax > 0 ? static_cast<float>(pair.second) / axisMax : 0.0f;
        const int barHeight = static_cast<int>(chartHeight * ratio);
        const int xPos = xStart + i * (barWidth * 2 + spacing);
        const int yTop = chartHeight - barHeight;

        const QColor barColor = (i % 2 == 0)
                                    ? ReportsPage::ColorAccent.darker(110)
                                    : ReportsPage::ColorAccent.lighter(115);
        painter.fillRect(xPos, yTop, barWidth, barHeight, barColor);

        painter.setPen(ReportsPage::ColorTextMuted);
        QFontMetrics fm(painter.font());
        const QString elided = fm.elidedText(pair.first, Qt::ElideRight, barWidth + spacing);
        painter.drawText(xPos - spacing / 2, height - 4, elided);
    }

    painter.setPen(ReportsPage::ColorTextMuted);
    for (int i = 0; i <= gridLines; ++i) {
        const int value = i * step;
        const int y = chartHeight - static_cast<int>(chartHeight * (static_cast<float>(value) / axisMax));
        painter.drawLine(0, y, width, y);
        const QString val = QString::number(value);
        painter.drawText(2, y - 2, val);
    }
}

// ---------------------------------------------------------------------------
ReportsPage::ReportsPage(QWidget* parent) : QWidget(parent)
{
    setupUi();
    refresh();
}

void ReportsPage::refresh()
{
    populateKpis();
    populateCategoryChart();
    populateStatusDonut();
}

// ---------------------------------------------------------------------------
// UI construction
// ---------------------------------------------------------------------------
void ReportsPage::setupUi()
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(32, 28, 32, 28);
    mainLayout->setSpacing(16);

    // ---------- Title ----------
    auto* titleLabel = new QLabel(tr("Analytics & Reports"), this);
    titleLabel->setStyleSheet(QString(
                                  "font-family:'EB Garamond',serif; font-size:22px; font-weight:bold; color:%1;")
                                  .arg(ColorTextPrimary.name()));
    mainLayout->addWidget(titleLabel);

    // ---------- Filter / action row ----------
    auto* filterRow = new QHBoxLayout();
    filterRow->setSpacing(10);

    m_categoryFilter = new QComboBox(this);
    m_categoryFilter->addItem(tr("All Categories"), "");
    m_categoryFilter->setFixedHeight(34);
    m_categoryFilter->setMinimumWidth(150);
    m_categoryFilter->setStyleSheet(
        "QComboBox { background:#2A2C2A; color:#F5F5F5; border:1px solid #4A4C4A;"
        "border-radius:6px; padding:0 10px; font-size:12px; }"
        "QComboBox QAbstractItemView { background:#2A2C2A; color:#F5F5F5;"
        "selection-background-color:#1F4A00; selection-color:#9FE870; }");

    m_dateRangeFilter = new QComboBox(this);
    m_dateRangeFilter->addItem(tr("Year to Date"), "ytd");
    m_dateRangeFilter->addItem(tr("Last 30 Days"), "30d");
    m_dateRangeFilter->addItem(tr("Last 90 Days"), "90d");
    m_dateRangeFilter->addItem(tr("All Time"), "all");
    m_dateRangeFilter->setFixedHeight(34);
    m_dateRangeFilter->setMinimumWidth(130);
    m_dateRangeFilter->setStyleSheet(m_categoryFilter->styleSheet());

    connect(m_categoryFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ReportsPage::onFilterChanged);
    connect(m_dateRangeFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ReportsPage::onFilterChanged);

    m_exportCsvBtn = new QPushButton(tr("EXPORT CSV"), this);
    m_exportCsvBtn->setCursor(Qt::PointingHandCursor);
    m_exportCsvBtn->setFixedHeight(34);
    m_exportCsvBtn->setStyleSheet(
        "QPushButton { border:1px solid #5A8A40; background:transparent; color:#9FE870;"
        "padding:0 14px; border-radius:6px; font-size:12px; font-weight:600; }"
        "QPushButton:hover { background:#1F4A00; }");
    connect(m_exportCsvBtn, &QPushButton::clicked, this, &ReportsPage::onExportCsv);

    m_generatePdfBtn = new QPushButton(tr("GENERATE PDF"), this);
    m_generatePdfBtn->setCursor(Qt::PointingHandCursor);
    m_generatePdfBtn->setFixedHeight(34);
    m_generatePdfBtn->setStyleSheet(
        "QPushButton { background:#9FE870; color:#163300; border:none;"
        "padding:0 14px; border-radius:6px; font-size:12px; font-weight:600; }"
        "QPushButton:hover { background:#B5F285; }");
    connect(m_generatePdfBtn, &QPushButton::clicked, this, &ReportsPage::onGeneratePdf);

    filterRow->addWidget(m_categoryFilter);
    filterRow->addWidget(m_dateRangeFilter);
    filterRow->addStretch();
    filterRow->addWidget(m_exportCsvBtn);
    filterRow->addWidget(m_generatePdfBtn);
    mainLayout->addLayout(filterRow);

    // ---------- KPI row ----------
    auto* kpiContainer = new QWidget(this);
    m_kpiLayout = new QHBoxLayout(kpiContainer);
    m_kpiLayout->setContentsMargins(0, 0, 0, 0);
    m_kpiLayout->setSpacing(12);
    mainLayout->addWidget(kpiContainer);

    // ---------- Chart row: bar (category dist) + donut (status breakdown) --
    auto* chartRow = new QHBoxLayout();
    chartRow->setSpacing(12);

    auto* barCard = new QFrame(this);
    barCard->setStyleSheet(
        "background:#2A2C2A; border:1px solid #3A3C3A; border-radius:8px;");
    auto* barCardLayout = new QVBoxLayout(barCard);
    barCardLayout->setContentsMargins(18, 16, 18, 16);
    auto* barTitle = new QLabel(tr("ASSET DISTRIBUTION BY CATEGORY"), barCard);
    barTitle->setStyleSheet(
        "font-size:11px; font-weight:bold; color:#9FE870;"
        "text-transform:uppercase; letter-spacing:1px;");
    barCardLayout->addWidget(barTitle);
    m_categoryChart = new BarChartWidget(barCard);
    barCardLayout->addWidget(m_categoryChart);

    auto* donutCard = new QFrame(this);
    donutCard->setStyleSheet(
        "background:#2A2C2A; border:1px solid #3A3C3A; border-radius:8px;");
    donutCard->setMinimumWidth(300);
    auto* donutCardLayout = new QVBoxLayout(donutCard);
    donutCardLayout->setContentsMargins(18, 16, 18, 16);
    auto* donutTitle = new QLabel(tr("ASSET STATUS BREAKDOWN"), donutCard);
    donutTitle->setStyleSheet(
        "font-size:11px; font-weight:bold; color:#9FE870;"
        "text-transform:uppercase; letter-spacing:1px;");
    donutCardLayout->addWidget(donutTitle);

    auto* chart = new QChart();
    chart->setBackgroundVisible(false);
    chart->setMargins(QMargins(0, 0, 0, 0));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignRight);
    chart->legend()->setLabelColor(ColorTextMuted);
    chart->legend()->setFont(QFont("", 9));
    chart->setAnimationOptions(QChart::SeriesAnimations);

    m_statusPieSeries = new QPieSeries();
    m_statusPieSeries->setHoleSize(0.55);
    chart->addSeries(m_statusPieSeries);

    m_statusDonutView = new QChartView(chart, donutCard);
    m_statusDonutView->setRenderHint(QPainter::Antialiasing);
    m_statusDonutView->setStyleSheet("background: transparent;");
    m_statusDonutView->setMinimumHeight(220);
    donutCardLayout->addWidget(m_statusDonutView);

    chartRow->addWidget(barCard, 3);
    chartRow->addWidget(donutCard, 2);
    mainLayout->addLayout(chartRow);

    // ---------- Trend chart placeholder (stubbed for this session) ----------
    auto* trendCard = new QFrame(this);
    trendCard->setStyleSheet(
        "background:#2A2C2A; border:1px solid #3A3C3A; border-radius:8px;");
    trendCard->setMinimumHeight(100);
    auto* trendLayout = new QVBoxLayout(trendCard);
    trendLayout->setContentsMargins(18, 16, 18, 16);
    auto* trendTitle = new QLabel(tr("ASSET ACQUISITION & DEPRECIATION TREND"), trendCard);
    trendTitle->setStyleSheet(
        "font-size:11px; font-weight:bold; color:#9FE870;"
        "text-transform:uppercase; letter-spacing:1px;");
    trendLayout->addWidget(trendTitle);
    auto* comingSoon = new QLabel(tr("Coming soon — historical trend visualization"), trendCard);
    comingSoon->setStyleSheet("color:#6A6C6A; font-size:12px; padding-top:8px;");
    comingSoon->setAlignment(Qt::AlignCenter);
    trendLayout->addWidget(comingSoon, 1);
    mainLayout->addWidget(trendCard);

    setStyleSheet("ReportsPage { background-color:#1E201E; }");
}

// ---------------------------------------------------------------------------
QFrame* ReportsPage::createKpiCard(const QString& label, const QString& value,
                                   const QString& trendText, const QColor& trendColor,
                                   const QColor& accentColor)
{
    auto* frame = new QFrame(this);
    frame->setStyleSheet(QString(
        "QFrame { background:#3D3F3D; border:1px solid #4A4C4A; border-radius:8px; }"));

    auto* lay = new QVBoxLayout(frame);
    lay->setContentsMargins(18, 16, 18, 16);
    lay->setSpacing(6);

    auto* topRow = new QHBoxLayout();
    auto* lbl = new QLabel(label.toUpper(), frame);
    lbl->setStyleSheet(
        "font-size:11px; color:#9A9C9A; letter-spacing:0.5px; background:transparent;");
    auto* swatch = new QLabel(frame);
    swatch->setFixedSize(8, 8);
    swatch->setStyleSheet(QString("background-color:%1; border-radius:4px;")
                              .arg(accentColor.name()));
    topRow->addWidget(lbl);
    topRow->addStretch();
    topRow->addWidget(swatch);
    lay->addLayout(topRow);

    auto* val = new QLabel(value, frame);
    val->setStyleSheet(QString(
                           "font-family:'EB Garamond',serif; font-size:26px; font-weight:600;"
                           "color:%1; background:transparent;").arg(accentColor.name()));
    lay->addWidget(val);

    auto* trend = new QLabel(trendText, frame);
    trend->setStyleSheet(QString(
                             "font-size:11px; color:%1; background:transparent;").arg(trendColor.name()));
    lay->addWidget(trend);

    m_kpiLayout->addWidget(frame);
    return frame;
}

// ---------------------------------------------------------------------------
void ReportsPage::populateKpis()
{
    QLayoutItem* item;
    while ((item = m_kpiLayout->takeAt(0))) {
        delete item->widget();
        delete item;
    }

    QSqlQuery q;

    int total = 0, assigned = 0;
    double totalValue = 0.0, maintenanceCost = 0.0;

    if (q.exec("SELECT COUNT(*), COALESCE(SUM(purchase_price),0) FROM assets") && q.next()) {
        total = q.value(0).toInt();
        totalValue = q.value(1).toDouble();
    }

    if (q.exec("SELECT COUNT(*) FROM assets WHERE status='assigned'") && q.next())
        assigned = q.value(0).toInt();

    if (q.exec("SELECT COALESCE(SUM(cost),0) FROM maintenance_logs") && q.next())
        maintenanceCost = q.value(0).toDouble();

    const int utilization = total > 0 ? (assigned * 100) / total : 0;

    auto formatMoney = [](double v) -> QString {
        if (v >= 1000000) return QString("$%1M").arg(v / 1000000.0, 0, 'f', 1);
        if (v >= 1000)    return QString("$%1K").arg(v / 1000.0, 0, 'f', 0);
        return QString("$%1").arg(v, 0, 'f', 0);
    };

    createKpiCard(tr("Total Assets"), QString::number(total),
                  tr("Across all categories"), ColorTextMuted, ColorAccent);
    createKpiCard(tr("Total Value"), formatMoney(totalValue),
                  tr("Current book value"), ColorTextMuted, ColorAssigned);
    createKpiCard(tr("Assigned Assets"), QString::number(assigned),
                  tr("%1% utilization rate").arg(utilization), ColorTextMuted, ColorAccent);
    createKpiCard(tr("Maintenance Cost"), formatMoney(maintenanceCost),
                  tr("Year to date"), ColorTextMuted, ColorMaintenance);
}

// ---------------------------------------------------------------------------
void ReportsPage::populateCategoryChart()
{
    QSqlQuery q;
    const QString sql =
        "SELECT c.name, COUNT(a.id) AS cnt "
        "FROM categories c "
        "LEFT JOIN assets a ON a.category_id = c.id "
        "GROUP BY c.id ORDER BY cnt DESC";

    if (!q.exec(sql)) {
        qWarning() << "ReportsPage::populateCategoryChart failed:" << q.lastError().text();
        m_categoryChart->setData({});
        return;
    }

    QVector<QPair<QString,int>> data;
    while (q.next())
        data.append({q.value(0).toString(), q.value(1).toInt()});
    m_categoryChart->setData(data);
}

// ---------------------------------------------------------------------------
void ReportsPage::populateStatusDonut()
{
    if (!m_statusPieSeries) return;
    m_statusPieSeries->clear();

    QSqlQuery q;
    if (!q.exec("SELECT status, COUNT(*) FROM assets GROUP BY status")) {
        qWarning() << "ReportsPage::populateStatusDonut failed:" << q.lastError().text();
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

        QPieSlice* slice = m_statusPieSeries->append(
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
void ReportsPage::onFilterChanged()
{
    refresh();
}

// ---------------------------------------------------------------------------
void ReportsPage::onExportCsv()
{
    const QString defaultDir =
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    const QString fileName = QFileDialog::getSaveFileName(
        this, tr("Export Assets to CSV"),
        defaultDir + "/assetcore_export_" +
            QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss") + ".csv",
        tr("CSV Files (*.csv)"));

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, tr("Export Failed"),
                              tr("Could not open file for writing."));
        return;
    }

    QTextStream out(&file);
    out << "Asset Tag,Name,Category,Status,Location,Assigned To,Purchase Date,Purchase Price\n";

    QSqlQuery q;
    const QString sql =
        "SELECT a.asset_tag, a.name, c.name, a.status, a.location, "
        "       COALESCE(e.full_name,'Unassigned'), a.purchase_date, a.purchase_price "
        "FROM assets a "
        "LEFT JOIN categories c ON c.id = a.category_id "
        "LEFT JOIN assignments asg ON asg.asset_id = a.id AND asg.returned_date IS NULL "
        "LEFT JOIN employees e ON e.id = asg.employee_id "
        "ORDER BY a.asset_tag";

    if (!q.exec(sql)) {
        QMessageBox::critical(this, tr("Export Failed"), q.lastError().text());
        return;
    }

    auto csvEscape = [](const QString& field) -> QString {
        if (field.contains(',') || field.contains('"') || field.contains('\n')) {
            QString escaped = field;
            escaped.replace('"', "\"\"");
            return "\"" + escaped + "\"";
        }
        return field;
    };

    int rowCount = 0;
    while (q.next()) {
        QStringList fields;
        for (int col = 0; col < 8; ++col)
            fields << csvEscape(q.value(col).toString());
        out << fields.join(',') << "\n";
        ++rowCount;
    }

    file.close();

    QMessageBox::information(this, tr("Export Complete"),
                             tr("%1 assets exported to:\n%2").arg(rowCount).arg(fileName));
}

// ---------------------------------------------------------------------------
void ReportsPage::onGeneratePdf()
{
    QMessageBox::information(this, tr("Coming Soon"),
                             tr("PDF report generation is not yet implemented.\n"
                                "Use Export CSV for now — full PDF support is planned for a future release."));
}