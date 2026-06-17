#pragma once
// filtercombo.h -- labelled QComboBox for filter bars
#include <QWidget>
#include <QComboBox>
#include <QLabel>

class FilterCombo : public QWidget
{
    Q_OBJECT
public:
    explicit FilterCombo(const QString& label,
                         const QStringList& options,
                         QWidget* parent = nullptr);
    QString currentValue() const;
    void    reset();

signals:
    void filterChanged(const QString& value);

private:
    QComboBox* m_combo;
    QLabel*    m_label;
};
