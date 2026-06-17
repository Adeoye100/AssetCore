#pragma once

// Sidebar.h -- AssetCore vertical navigation sidebar

// NavItem is FULLY defined here before QList<NavItem*> use.

// This resolves the incomplete-type static assertion failure.

#include <QWidget>

#include <QList>

#include <QLabel>

#include <QVBoxLayout>

#include <QMouseEvent>


// NavItem: complete class definition BEFORE QList<NavItem*> anywhere

class NavItem : public QWidget

{

    Q_OBJECT

public:

    explicit NavItem(const QString& icon,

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


    void mousePressEvent(QMouseEvent* event) override;

    void enterEvent(QEnterEvent* event) override;

    void leaveEvent(QEvent* event) override;

    void updateStyle();

};


// Sidebar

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

    void addNavItem(const QString& icon, const QString& label, int index);

};