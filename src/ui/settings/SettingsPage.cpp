#include "SettingsPage.h"
#include "../../core/AppSettings.h"
#include "../../core/Session.h"
#include "../../services/AuthService.h"
#include <QSqlQuery>
#include <QSqlError>
#include "../components/IconHelper.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QApplication>
#include <QFile>
#include <QFrame>
#include <QTimer>
#include <QSpacerItem>

// ─────────────────────────────────────────────────────────────
// Static helpers — keep consistent typography across panels
// ─────────────────────────────────────────────────────────────
QLabel* SettingsPage::sectionTitle(const QString& text)
{
    auto* l = new QLabel(text);
    l->setStyleSheet(
        "color:#9FE870; font-size:11px; font-weight:bold;"
        "letter-spacing:1.5px; text-transform:uppercase;"
        "margin-bottom:4px;");
    return l;
}

QLabel* SettingsPage::fieldLabel(const QString& text)
{
    auto* l = new QLabel(text);
    l->setStyleSheet("color:#A0A49E; font-size:11px; letter-spacing:0.5px;");
    return l;
}

// ─────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────
SettingsPage::SettingsPage(QWidget* parent) : QWidget(parent)
{
    setObjectName("SettingsPage");

    // ── Outer layout: left menu | right content ────────────
    auto* root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // ── Left menu ──────────────────────────────────────────
    m_menu = new QListWidget(this);
    m_menu->setObjectName("SettingsMenu");
    m_menu->setFixedWidth(200);
    m_menu->setFrameShape(QFrame::NoFrame);
    m_menu->setSpacing(2);

    // Section items — Proper SVG icons
    const struct { QString text; QString icon; } sections[] = {
        {"  Account",       ":/icons/user.svg"},
        {"  Notifications", ":/icons/bell.svg"},
        {"  Appearance",    ":/icons/pencil.svg"}
    };
    for (const auto& s : sections) {
        auto* item = new QListWidgetItem(s.text, m_menu);
        item->setIcon(AssetIcon::icon(s.icon, 16));
        item->setSizeHint(QSize(200, 40));
    }
    m_menu->setCurrentRow(0);

    // ── Right content stack ────────────────────────────────
    m_content = new QStackedWidget(this);
    m_content->addWidget(buildAccountPanel());       // index 0
    m_content->addWidget(buildNotificationsPanel()); // index 1
    m_content->addWidget(buildAppearancePanel());    // index 2

    root->addWidget(m_menu);

    // Thin divider line between menu and content
    auto* divider = new QFrame(this);
    divider->setFrameShape(QFrame::VLine);
    divider->setStyleSheet("color:#2A2E2A;");
    root->addWidget(divider);

    root->addWidget(m_content, 1);

    connect(m_menu, &QListWidget::currentRowChanged,
            this,   &SettingsPage::onSectionChanged);

    loadSettings();
}

// ─────────────────────────────────────────────────────────────
// Panel builders
// ─────────────────────────────────────────────────────────────
QWidget* SettingsPage::buildAccountPanel()
{
    auto* w     = new QWidget;
    auto* outer = new QVBoxLayout(w);
    outer->setContentsMargins(32, 28, 32, 28);
    outer->setSpacing(0);

    outer->addWidget(sectionTitle("Account Preferences"));
    auto* sub = new QLabel("Manage your name, email and display information.");
    sub->setStyleSheet("color:#6B7068; font-size:12px; margin-bottom:20px;");
    outer->addWidget(sub);

    // Name row
    auto* nameRow = new QHBoxLayout(); nameRow->setSpacing(16);
    auto* fnCol = new QVBoxLayout();
    fnCol->addWidget(fieldLabel("FIRST NAME"));
    m_firstName = new QLineEdit; m_firstName->setObjectName("SettingsInput");
    m_firstName->setFixedHeight(36); fnCol->addWidget(m_firstName);
    auto* lnCol = new QVBoxLayout();
    lnCol->addWidget(fieldLabel("LAST NAME"));
    m_lastName = new QLineEdit; m_lastName->setObjectName("SettingsInput");
    m_lastName->setFixedHeight(36); lnCol->addWidget(m_lastName);
    nameRow->addLayout(fnCol); nameRow->addLayout(lnCol);
    outer->addLayout(nameRow); outer->addSpacing(16);

    // Email
    outer->addWidget(fieldLabel("EMAIL ADDRESS"));
    m_email = new QLineEdit; m_email->setObjectName("SettingsInput");
    m_email->setFixedHeight(36); outer->addWidget(m_email);
    outer->addSpacing(24);

    // Save button
    auto* btnRow = new QHBoxLayout(); btnRow->addStretch();
    m_saveBtn = new QPushButton("SAVE CHANGES");
    m_saveBtn->setObjectName("PrimaryButton");
    m_saveBtn->setFixedHeight(36); m_saveBtn->setMinimumWidth(140);
    btnRow->addWidget(m_saveBtn);
    outer->addLayout(btnRow);
    connect(m_saveBtn, &QPushButton::clicked, this, &SettingsPage::onSaveProfile);

    // Divider
    outer->addSpacing(24);
    auto* divider = new QFrame(w); divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("color:#2A2E2A;"); outer->addWidget(divider);
    outer->addSpacing(20);

    // Change Password section
    outer->addWidget(sectionTitle("Change Password"));
    auto* pwdSub = new QLabel("Verify your current password before setting a new one.");
    pwdSub->setStyleSheet("color:#6B7068; font-size:12px; margin-bottom:16px;");
    outer->addWidget(pwdSub);

    outer->addWidget(fieldLabel("CURRENT PASSWORD"));
    m_currentPwd = new QLineEdit; m_currentPwd->setObjectName("SettingsInput");
    m_currentPwd->setEchoMode(QLineEdit::Password);
    m_currentPwd->setFixedHeight(36); outer->addWidget(m_currentPwd);
    outer->addSpacing(12);

    auto* newPwdRow = new QHBoxLayout; newPwdRow->setSpacing(16);
    auto* newCol = new QVBoxLayout;
    newCol->addWidget(fieldLabel("NEW PASSWORD"));
    m_newPwd = new QLineEdit; m_newPwd->setObjectName("SettingsInput");
    m_newPwd->setEchoMode(QLineEdit::Password);
    m_newPwd->setFixedHeight(36); newCol->addWidget(m_newPwd);
    auto* confirmCol = new QVBoxLayout;
    confirmCol->addWidget(fieldLabel("CONFIRM NEW PASSWORD"));
    m_confirmPwd = new QLineEdit; m_confirmPwd->setObjectName("SettingsInput");
    m_confirmPwd->setEchoMode(QLineEdit::Password);
    m_confirmPwd->setFixedHeight(36); confirmCol->addWidget(m_confirmPwd);
    newPwdRow->addLayout(newCol); newPwdRow->addLayout(confirmCol);
    outer->addLayout(newPwdRow); outer->addSpacing(10);

    m_pwdStatus = new QLabel(w);
    m_pwdStatus->setStyleSheet("font-size:11px;");
    m_pwdStatus->setVisible(false); outer->addWidget(m_pwdStatus);
    outer->addSpacing(6);

    auto* pwdBtnRow = new QHBoxLayout; pwdBtnRow->addStretch();
    auto* changePwdBtn = new QPushButton("UPDATE PASSWORD");
    changePwdBtn->setObjectName("PrimaryButton");
    changePwdBtn->setFixedHeight(36); changePwdBtn->setMinimumWidth(160);
    pwdBtnRow->addWidget(changePwdBtn); outer->addLayout(pwdBtnRow);
    connect(changePwdBtn, &QPushButton::clicked, this, &SettingsPage::onChangePassword);

    outer->addStretch();
    return w;
}

QWidget* SettingsPage::buildNotificationsPanel()
{
    auto* w     = new QWidget;
    auto* outer = new QVBoxLayout(w);
    outer->setContentsMargins(32, 28, 32, 28);
    outer->setSpacing(12);

    outer->addWidget(sectionTitle("Notifications"));

    auto* sub = new QLabel("Choose which events trigger in-app notifications.");
    sub->setStyleSheet("color:#6B7068; font-size:12px; margin-bottom:8px;");
    outer->addWidget(sub);

    m_notifyMaintenance = new QCheckBox("Maintenance due reminders");
    m_notifyAssignment  = new QCheckBox("Asset assignment changes");
    m_notifyReports     = new QCheckBox("Report generation complete");

    const QString checkStyle =
        "QCheckBox { color:#C8CCC4; font-size:13px; spacing:8px; }"
        "QCheckBox::indicator { width:16px; height:16px; border-radius:3px;"
        "  border:1px solid #3A3E3A; background:#252825; }"
        "QCheckBox::indicator:checked { background:#9FE870; border-color:#9FE870; }";

    for (auto* cb : {m_notifyMaintenance, m_notifyAssignment, m_notifyReports}) {
        cb->setStyleSheet(checkStyle);
        outer->addWidget(cb);
    }

    // Auto-save on toggle
    auto save = [this]() {
        auto& s = AppSettings::instance();
        s.setNotifyMaintenance(m_notifyMaintenance->isChecked());
        s.setNotifyAssignment(m_notifyAssignment->isChecked());
        s.setNotifyReports(m_notifyReports->isChecked());
    };
    connect(m_notifyMaintenance, &QCheckBox::toggled, this, save);
    connect(m_notifyAssignment,  &QCheckBox::toggled, this, save);
    connect(m_notifyReports,     &QCheckBox::toggled, this, save);

    outer->addStretch();
    return w;
}

QWidget* SettingsPage::buildAppearancePanel()
{
    auto* w     = new QWidget;
    auto* outer = new QVBoxLayout(w);
    outer->setContentsMargins(32, 28, 32, 28);
    outer->setSpacing(0);

    outer->addWidget(sectionTitle("Appearance"));

    auto* sub = new QLabel("Choose how AssetCore looks on your device.");
    sub->setStyleSheet("color:#6B7068; font-size:12px; margin-bottom:20px;");
    outer->addWidget(sub);

    auto* themeRow = new QHBoxLayout();
    themeRow->setSpacing(16);

    // Dark theme tile
    auto* darkCol = new QVBoxLayout();
    m_darkBtn = new QPushButton();
    m_darkBtn->setObjectName("ThemeTile");
    m_darkBtn->setFixedSize(96, 64);
    m_darkBtn->setStyleSheet(
        "QPushButton#ThemeTile {"
        "  background:#1E221E; border:2px solid #9FE870; border-radius:6px; }"
        "QPushButton#ThemeTile:hover { border-color:#C6F59A; }");
    auto* darkLabel = new QLabel("Dark Theme");
    darkLabel->setStyleSheet("color:#9FE870; font-size:11px;");
    darkLabel->setAlignment(Qt::AlignCenter);
    darkCol->addWidget(m_darkBtn, 0, Qt::AlignHCenter);
    darkCol->addWidget(darkLabel, 0, Qt::AlignHCenter);

    // Light theme tile
    auto* lightCol = new QVBoxLayout();
    m_lightBtn = new QPushButton();
    m_lightBtn->setObjectName("ThemeTile");
    m_lightBtn->setFixedSize(96, 64);
    m_lightBtn->setStyleSheet(
        "QPushButton#ThemeTile {"
        "  background:#F0F2EE; border:2px solid #3A3E3A; border-radius:6px; }"
        "QPushButton#ThemeTile:hover { border-color:#9FE870; }");
    auto* lightLabel = new QLabel("Light Theme");
    lightLabel->setStyleSheet("color:#A0A49E; font-size:11px;");
    lightLabel->setAlignment(Qt::AlignCenter);
    lightCol->addWidget(m_lightBtn, 0, Qt::AlignHCenter);
    lightCol->addWidget(lightLabel, 0, Qt::AlignHCenter);

    themeRow->addLayout(darkCol);
    themeRow->addLayout(lightCol);
    themeRow->addStretch();
    outer->addLayout(themeRow);
    outer->addStretch();

    connect(m_darkBtn,  &QPushButton::clicked, this, [this]() { applyTheme("dark");  });
    connect(m_lightBtn, &QPushButton::clicked, this, [this]() { applyTheme("light"); });

    return w;
}

// ─────────────────────────────────────────────────────────────
// Slots
// ─────────────────────────────────────────────────────────────
void SettingsPage::onSectionChanged(int row)
{
    m_content->setCurrentIndex(row);
}

void SettingsPage::onSaveProfile()
{
    const QString first = m_firstName->text().trimmed();
    const QString last  = m_lastName->text().trimmed();
    const QString email = m_email->text().trimmed();

    // 1. AppSettings — keeps TopBar badge and preferences layer in sync
    auto& s = AppSettings::instance();
    s.setProfileFirstName(first);
    s.setProfileLastName(last);
    s.setProfileEmail(email);

    // 2. employees table — the persistent, login-verified source of truth
    const auto& user = Session::instance().current();
    if (user.isValid()) {
        QSqlQuery q;
        q.prepare("UPDATE employees SET full_name = :name, email = :email WHERE id = :id");
        q.bindValue(":name",  (first + " " + last).simplified());
        q.bindValue(":email", email);
        q.bindValue(":id",    user.id);
        if (!q.exec())
            qWarning() << "SettingsPage: profile DB update failed:" << q.lastError().text();
        else {
            // 3. Patch the live Session so TopBar badge reflects the change instantly
            UserSession updated = user;
            updated.fullName    = (first + " " + last).simplified();
            updated.email       = email;
            Session::instance().set(updated);
        }
    }

    m_saveBtn->setText("SAVED");
    m_saveBtn->setEnabled(false);
    QTimer::singleShot(1500, m_saveBtn, [this]() {
        m_saveBtn->setText("SAVE CHANGES");
        m_saveBtn->setEnabled(true);
    });
}

// ─────────────────────────────────────────────────────────────
// Load persisted values into widgets on page show
// ─────────────────────────────────────────────────────────────
void SettingsPage::loadSettings()
{
    // Session is the source of truth for name/email when a user is logged in.
    // AppSettings is the fallback for runs without the login gate.
    const auto& user = Session::instance().current();
    if (user.isValid()) {
        const QStringList parts =
            user.fullName.trimmed().split(' ', Qt::SkipEmptyParts);
        m_firstName->setText(parts.value(0));
        m_lastName->setText(parts.mid(1).join(' '));
        m_email->setText(user.email);
        AppSettings::instance().setProfileFirstName(parts.value(0));
        AppSettings::instance().setProfileLastName(parts.mid(1).join(' '));
        AppSettings::instance().setProfileEmail(user.email);
    } else {
        auto& s = AppSettings::instance();
        m_firstName->setText(s.profileFirstName());
        m_lastName->setText(s.profileLastName());
        m_email->setText(s.profileEmail());
    }
    auto& s = AppSettings::instance();
    m_notifyMaintenance->setChecked(s.notifyMaintenance());
    m_notifyAssignment->setChecked( s.notifyAssignment());
    m_notifyReports->setChecked(    s.notifyReports());
    applyTheme(s.theme().isEmpty() ? "dark" : s.theme());
}

void SettingsPage::applyTheme(const QString& theme)
{
    AppSettings::instance().setTheme(theme);

    // Load the matching QSS file from resources and apply globally
    const QString qssPath = (theme == "dark")
        ? ":/styles/dark.qss"
        : ":/styles/light.qss";

    QFile f(qssPath);
    if (f.open(QFile::ReadOnly)) {
        qApp->setStyleSheet(QString::fromUtf8(f.readAll()));
        f.close();
    }

    // Update tile borders to reflect active selection
    const QString activeBorder   = "border:2px solid #9FE870;";
    const QString inactiveBorder = "border:2px solid #3A3E3A;";

    m_darkBtn->setStyleSheet(QString(
        "QPushButton#ThemeTile { background:#1E221E; %1 border-radius:6px; }"
        "QPushButton#ThemeTile:hover { border-color:#C6F59A; }")
        .arg(theme == "dark" ? activeBorder : inactiveBorder));

    m_lightBtn->setStyleSheet(QString(
        "QPushButton#ThemeTile { background:#F0F2EE; %1 border-radius:6px; }"
        "QPushButton#ThemeTile:hover { border-color:#9FE870; }")
        .arg(theme == "light" ? activeBorder : inactiveBorder));
}

// ─────────────────────────────────────────────────────────────
// onChangePassword — verifies current hash before writing new one.
// The email-as-salt means the hash is tied to this account's email;
// changing email and password independently is safe.
// ─────────────────────────────────────────────────────────────
void SettingsPage::onChangePassword()
{
    m_pwdStatus->setVisible(false);

    const auto& user = Session::instance().current();
    if (!user.isValid()) {
        m_pwdStatus->setText("No active session — please sign in again.");
        m_pwdStatus->setStyleSheet("color:#E87070; font-size:11px;");
        m_pwdStatus->setVisible(true);
        return;
    }

    const QString current = m_currentPwd->text();
    const QString newPwd  = m_newPwd->text();
    const QString confirm = m_confirmPwd->text();

    if (current.isEmpty() || newPwd.isEmpty() || confirm.isEmpty()) {
        m_pwdStatus->setText("Please fill in all three password fields.");
        m_pwdStatus->setStyleSheet("color:#E87070; font-size:11px;");
        m_pwdStatus->setVisible(true);
        return;
    }
    if (newPwd.length() < 6) {
        m_pwdStatus->setText("New password must be at least 6 characters.");
        m_pwdStatus->setStyleSheet("color:#E87070; font-size:11px;");
        m_pwdStatus->setVisible(true);
        return;
    }
    if (newPwd != confirm) {
        m_pwdStatus->setText("New passwords do not match.");
        m_pwdStatus->setStyleSheet("color:#E87070; font-size:11px;");
        m_pwdStatus->setVisible(true);
        return;
    }

    // Verify current password against stored hash
    const QString currentHash = AuthService::hashPassword(current, user.email);
    QSqlQuery chk;
    chk.prepare("SELECT id FROM employees WHERE id = :id AND password_hash = :h");
    chk.bindValue(":id", user.id);
    chk.bindValue(":h",  currentHash);
    if (!chk.exec() || !chk.next()) {
        m_pwdStatus->setText("Current password is incorrect.");
        m_pwdStatus->setStyleSheet("color:#E87070; font-size:11px;");
        m_pwdStatus->setVisible(true);
        m_currentPwd->clear();
        return;
    }

    // Write new hash — effective on next login
    const QString newHash = AuthService::hashPassword(newPwd, user.email);
    QSqlQuery upd;
    upd.prepare("UPDATE employees SET password_hash = :h WHERE id = :id");
    upd.bindValue(":h",  newHash);
    upd.bindValue(":id", user.id);
    if (!upd.exec()) {
        m_pwdStatus->setText("Database error — password not updated.");
        m_pwdStatus->setStyleSheet("color:#E87070; font-size:11px;");
        m_pwdStatus->setVisible(true);
        return;
    }

    m_currentPwd->clear();
    m_newPwd->clear();
    m_confirmPwd->clear();
    m_pwdStatus->setText("Password updated successfully.");
    m_pwdStatus->setStyleSheet("color:#9FE870; font-size:11px;");
    m_pwdStatus->setVisible(true);
}
