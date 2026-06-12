#ifndef FILTERCOMBO_H
#define FILTERCOMBO_H

#include <QComboBox>
#include <QString>
#include <QStringList>

/**
 * FilterCombo — a styled QComboBox used in filter bars.
 * Wraps the "All X" placeholder logic and branded styling.
 * Reused across AssetListPage, AssignmentPage, ReportsPage.
 *
 * Mirror of: shadcn/ui Select component with brand theme.
 */
class FilterCombo : public QComboBox
{
    Q_OBJECT

public:
    explicit FilterCombo(const QString& allLabel,
                         const QStringList& options,
                         QWidget* parent = nullptr);

    // Returns "" when the "All" option is selected,
    // otherwise returns the selected value string.
    QString activeFilter() const;

    void resetToAll();

private:
    QString m_allLabel;
};

#endif // FILTERCOMBO_H