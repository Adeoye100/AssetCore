#pragma once
#include <QWidget>
class MaintenancePage : public QWidget {
    Q_OBJECT
public:
    explicit MaintenancePage(QWidget* parent = nullptr);
    void refresh();
};
