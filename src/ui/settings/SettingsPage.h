#pragma once

#include <QWidget>
#include <QListWidget>
#include <QStackedWidget>
#include <QLineEdit>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>

/**
 * SettingsPage — two-panel Settings UI (index 5 in MainWindow stack).
 *
 * Left  : section menu (Account Preferences / Notifications / Appearance)
 * Right : QStackedWidget that swaps per section
 *
 * All values are persisted via AppSettings (QSettings wrapper).
 * No role-based logic — simplicity first.
 */
class SettingsPage : public QWidget
{
    Q_OBJECT
public:
    explicit SettingsPage(QWidget* parent = nullptr);

private slots:
    void onSectionChanged(int row);
    void onSaveProfile();
    void onChangePassword();

private:
    // ── Layout ──────────────────────────────────────────────
    QListWidget*    m_menu;
    QStackedWidget* m_content;

    // ── Account Preferences panel ────────────────────────────
    QLineEdit*  m_firstName;
    QLineEdit*  m_lastName;
    QLineEdit*  m_email;
    QPushButton* m_saveBtn;

    // ── Password change ──────────────────────────
    QLineEdit*   m_currentPwd  = nullptr;
    QLineEdit*   m_newPwd      = nullptr;
    QLineEdit*   m_confirmPwd  = nullptr;
    QLabel*      m_pwdStatus   = nullptr;

    // ── Notifications panel ──────────────────────────────────
    QCheckBox*  m_notifyMaintenance;
    QCheckBox*  m_notifyAssignment;
    QCheckBox*  m_notifyReports;

    // ── Appearance panel ─────────────────────────────────────
    QPushButton* m_darkBtn;
    QPushButton* m_lightBtn;

    // ── Builders ─────────────────────────────────────────────
    QWidget* buildAccountPanel();
    QWidget* buildNotificationsPanel();
    QWidget* buildAppearancePanel();

    void loadSettings();
public:
    void applyTheme(const QString& theme);
private:
    static QLabel* sectionTitle(const QString& text);
    static QLabel* fieldLabel(const QString& text);
};
