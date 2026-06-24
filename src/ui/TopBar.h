#pragma once
#include <QWidget>
#include <QLabel>
#include <QLineEdit>

class QTimer;
class SearchDropdown;
class QPushButton;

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
    void themeToggled(const QString& newTheme);   // emitted when theme is toggled

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    void onTextEdited(const QString& text);
    void onDebounceTimeout();
    void onThemeToggleClicked();

private:
    void updateThemeIcon();

    QLabel*         m_pageTitle;
    QLineEdit*      m_searchInput;
    QLabel*         m_userBadge;
    QPushButton*    m_themeBtn;
    QTimer*         m_debounceTimer;
    SearchDropdown* m_dropdown;
};
