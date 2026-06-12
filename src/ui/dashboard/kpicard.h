#include <QWidget>
#include <QString>
#include <QIcon>

class KpiCard : public QWidget {
    Q_OBJECT
public:
    KpiCard(const QString& label, int value,
            const QIcon& icon, QWidget* parent = nullptr);
    void setValue(int value);
    QSize sizeHint() const override { return {220, 110}; }
protected:
    void paintEvent(QPaintEvent*) override;
private:
    QString m_label;
    int     m_value;
    QIcon   m_icon;
};