#pragma once
#include <QFrame>
#include <QString>
#include <QStringList>
#include <QList>

class QVBoxLayout;

struct SearchMatch {
    QString text;
    QString category;
    QString searchTerm;
};

class SearchDropdown : public QFrame
{
    Q_OBJECT
public:
    explicit SearchDropdown(QWidget* parent = nullptr);

    void showMatches(const QList<SearchMatch>& matches);
    void showRecent(const QStringList& recentSearches);
    void hideDropdown();
    void positionBelow(QWidget* anchor);

signals:
    void suggestionChosen(const QString& searchTerm);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QVBoxLayout* m_layout;
    void clearRows();
    void addRow(const QString& text, const QString& category,
               const QString& searchTerm, bool isRecent);
};
