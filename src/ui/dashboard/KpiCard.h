#pragma once
#include <QWidget>
#include <QString>
#include <QIcon>
#include <QPaintEvent>

class KpiCard : public QWidget
{
    Q_OBJECT
public:
    explicit KpiCard(const QString& label, int value,
                     const QIcon& icon, QWidget* parent = nullptr);

    void setValue(int value);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_label;
    int     m_value;
    QIcon   m_icon;
};