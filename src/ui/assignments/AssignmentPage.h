#pragma once
#include <QWidget>
class AssignmentPage : public QWidget {
    Q_OBJECT
public:
    explicit AssignmentPage(QWidget* parent = nullptr);
    void refresh();
};
