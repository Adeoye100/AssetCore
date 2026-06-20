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

private slots:
    void onGenerateReport();
    void onAddAsset();

private:
    void setupUi();
    void createKpiCard(const QString &label, int value, const QString &status,
                       const QColor &textColor);
    void populateKpiData();
    void populateChart();
    void populateActivity();
    void populateRecentTable();
    void clearKpiCards();

    bool eventFilter(QObject *obj, QEvent *event) override;

    // style constants
    static const QColor ColorSidebar      = QColor(0x16,0x33,0x00);
    static const QColor ColorAccent       = QColor(0x9F,0xE8,0x70);
    static const QColor ColorSurfaceDark  = QColor(0x2A,0x2C,0x2A);
    static const QColor ColorSurfaceCard  = QColor(0x3D,0x3F,0x3D);
    static const QColor ColorTextPrimary  = QColor(0xF5,0xF5,0xF5);
    static const QColor ColorTextMuted    = QColor(0x9A,0x9C,0x9A);
    static const QColor ColorMaintenance  = QColor(0xE8,0xC8,0x70);

    // UI components
    QLabel *titleLabel;
    QLineEdit *searchLineEdit;
    QPushButton *generateReportBtn;
    QPushButton *addAssetBtn;
    QLabel *welcomeLabel;
    QLabel *welcomeSubtitle;
    QWidget *welcomeContainer;
    QWidget *kpiContainer;
    QHBoxLayout *kpiLayout;
    class ChartWidget : public QWidget {
    public:
        explicit ChartWidget(QWidget *parent = nullptr);
        void setData(const QVector<QPair<QString,int>> &data);
    protected:
        void paintEvent(QPaintEvent *event) override;
    private:
        QVector<QPair<QString,int>> chartData;
    };
    ChartWidget *chartWidget;
    QWidget *activityContainer;
    QVBoxLayout *activityLayout;
    QTableWidget *recentTable;
};

#endif // DASHBOARDPAGE_H