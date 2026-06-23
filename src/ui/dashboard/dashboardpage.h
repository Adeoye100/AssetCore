#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QSqlQuery>
#include <QColor>
#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QVector>
#include <QPair>

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>

QT_USE_NAMESPACE

class DashboardPage : public QWidget
{
    Q_OBJECT
public:
    explicit DashboardPage(QWidget *parent = nullptr);
    ~DashboardPage();

public slots:
    void refresh();

signals:
    void kpiClicked(const QString &statusFilter);
    void reportRequested();

private slots:
    void onGenerateReport();
    void onAddAsset();

private:
    void setupUi();
    void createKpiCard(const QString &label, int value, const QString &status,
                       const QColor &textColor, const QString &trendText);
    void populateKpiData();
    void populateChart();
    void populateStatusDonut();
    void populateRecentTable();
    void clearKpiCards();
    QLabel *createStatusPill(const QString &status);

    bool eventFilter(QObject *obj, QEvent *event) override;

    // Style constants -- mirrors DashboardPage palette
    static const QColor ColorSidebar;
    static const QColor ColorAccent;
    static const QColor ColorSurfaceDark;
    static const QColor ColorSurfaceCard;
    static const QColor ColorTextPrimary;
    static const QColor ColorTextMuted;
    static const QColor ColorMaintenance;
    static const QColor ColorAssigned;
    static const QColor ColorRetired;

    // UI components
    QLabel *titleLabel;
    QLineEdit *searchLineEdit;
    QPushButton *generateReportBtn = nullptr;
    QPushButton *addAssetBtn;
    QLabel *welcomeLabel;
    QLabel *welcomeSubtitle;
    QWidget *welcomeContainer;
    QWidget *kpiContainer;
    QHBoxLayout *kpiLayout;

    class ChartWidget : public QWidget {
    public:
        explicit ChartWidget(QWidget *parent = nullptr);
        void setData(const QVector<QPair<QString,qint64>> &data);
    protected:
        void paintEvent(QPaintEvent *event) override;
    private:
        QVector<QPair<QString,qint64>> chartData;
    };
    ChartWidget *chartWidget;

    class NotificationBell : public QWidget {
    public:
        explicit NotificationBell(QWidget *parent = nullptr);
    protected:
        void paintEvent(QPaintEvent *event) override;
    };

    QTableWidget *recentTable;

    // Donut chart members -- status breakdown
    QPieSeries  *statusPieSeries  = nullptr;
    QChartView  *statusDonutView  = nullptr;
};

#endif // DASHBOARDPAGE_H
