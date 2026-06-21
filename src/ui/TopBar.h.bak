#pragma once
#include <QWidget>
#include <QLabel>
#include <QLineEdit>

class TopBar : public QWidget
{
    Q_OBJECT
public:
    explicit TopBar(QWidget* parent = nullptr);
    void setPageTitle(const QString& title);

signals:
    void searchTextChanged(const QString& text);

private:
    QLabel*    m_pageTitle;
    QLineEdit* m_searchInput;
    QLabel*    m_userBadge;
};
