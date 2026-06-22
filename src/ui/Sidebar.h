#pragma once
#include <QWidget>
#include <QList>
#include <QLabel>
#include <QVBoxLayout>
#include <QMouseEvent>

class NavItem : public QWidget
{
    Q_OBJECT
public:
    explicit NavItem(const QString& iconPath,
                     const QString& label,
                     int index,
                     QWidget* parent = nullptr);
    void setActive(bool active);
    int  pageIndex() const { return m_index; }

signals:
    void clicked(int index);

private:
    QLabel* m_iconLabel;
    QLabel* m_textLabel;
    int     m_index;
    bool    m_active = false;
    void mousePressEvent(QMouseEvent* e) override;
    void enterEvent(QEnterEvent* e) override;
    void leaveEvent(QEvent* e) override;
    void updateStyle();
};

class Sidebar : public QWidget
{
    Q_OBJECT
public:
    explicit Sidebar(QWidget* parent = nullptr);
    void setActiveIndex(int index);

signals:
    void pageChanged(int index);

private:
    QList<NavItem*> m_items;
    QVBoxLayout*    m_layout;
    QLabel*         m_logo;
    void setupUi();
    void addNavItem(const QString& icon,
                    const QString& label, int index);
};
