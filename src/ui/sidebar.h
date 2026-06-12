#pragma once
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

class NavItem : public QPushButton {
    Q_OBJECT
public:
    NavItem(const QString& icon, const QString& label,
            int index, QWidget* parent = nullptr);
    void setActive(bool active);
    int index() const { return m_index; }
private:
    int m_index;
};

class Sidebar : public QWidget {
    Q_OBJECT
signals:
    void navItemSelected(int pageIndex);
public:
    explicit Sidebar(QWidget* parent = nullptr);
    void setActiveIndex(int index);
private:
    QList<NavItem*> m_items;
    int m_activeIndex = 0;
};