#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QColor>
#include <QVector>
#include <QPair>

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>

QT_USE_NAMESPACE

    class ReportsPage : public QWidget
{
    Q_OBJECT
public:
    explicit ReportsPage(QWidget* parent = nullptr);

public slots:
    void refresh();

private slots:
    void onExportCsv();
    void onGeneratePdf();
    void onFilterChanged();

private:
    void setupUi();
    QFrame* createKpiCard(const QString& label, const QString& value,
                          const QString& trendText, const QColor& trendColor,
                          const QColor& accentColor);
    void populateKpis();
    void populateCategoryChart();
    void populateStatusDonut();

    // Style constants — mirrors DashboardPage palette
    static const QColor ColorAccent;
    static const QColor ColorSurfaceDark;
    static const QColor ColorSurfaceCard;
    static const QColor ColorTextPrimary;
    static const QColor ColorTextMuted;
    static const QColor ColorMaintenance;
    static const QColor ColorAssigned;
    static const QColor ColorRetired;

    QComboBox*   m_categoryFilter = nullptr;
    QComboBox*   m_dateRangeFilter = nullptr;
    QPushButton* m_exportCsvBtn   = nullptr;
    QPushButton* m_generatePdfBtn = nullptr;

    QHBoxLayout* m_kpiLayout = nullptr;

    class BarChartWidget : public QWidget {
    public:
        explicit BarChartWidget(QWidget* parent = nullptr);
        void setData(const QVector<QPair<QString,int>>& data);
    protected:
        void paintEvent(QPaintEvent* event) override;
    private:
        QVector<QPair<QString,int>> m_data;
    };
    BarChartWidget* m_categoryChart = nullptr;

    QChartView* m_statusDonutView = nullptr;
    QPieSeries* m_statusPieSeries = nullptr;
};