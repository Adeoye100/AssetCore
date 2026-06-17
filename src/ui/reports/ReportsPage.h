#pragma once
#include <QWidget>
class ReportsPage : public QWidget {
    Q_OBJECT
public:
    explicit ReportsPage(QWidget* parent = nullptr);
    void refresh();
};
