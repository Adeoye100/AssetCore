#pragma once
#include <QWidget>
#include <QLabel>
#include <QLineEdit>

class QTimer;
class SearchDropdown;

class TopBar : public QWidget
{
    Q_OBJECT
public:
    explicit TopBar(QWidget* parent = nullptr);
    void setPageTitle(const QString& title);

public slots:
    void updateBadgeInitials();

signals:
    void searchTextChanged(const QString& text);
    void searchSuggestionChosen(const QString& term);
    void profileClicked();                        // emitted when AD badge is clicked

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    void onTextEdited(const QString& text);
    void onDebounceTimeout();

private:
    QLabel*         m_pageTitle;
    QLineEdit*      m_searchInput;
    QLabel*         m_userBadge;
    QTimer*         m_debounceTimer;
    SearchDropdown* m_dropdown;
};
