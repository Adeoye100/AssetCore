#include "SettingsPage.h"
#include "../../core/AppSettings.h"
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
    auto* w      = new QWidget;
    auto* outer  = new QVBoxLayout(w);
    outer->setContentsMargins(32, 28, 32, 28);
    outer->setSpacing(0);

    outer->addWidget(sectionTitle("Account Preferences"));

    auto* sub = new QLabel("Manage your name, email and display information.");
    sub->setStyleSheet("color:#6B7068; font-size:12px; margin-bottom:20px;");
    outer->addWidget(sub);

    // ── Name row ──────────────────────────────────────────
    auto* nameRow = new QHBoxLayout();
    nameRow->setSpacing(16);

    auto* fnCol = new QVBoxLayout();
    fnCol->addWidget(fieldLabel("FIRST NAME"));
    m_firstName = new QLineEdit;
    m_firstName->setObjectName("SettingsInput");
    m_firstName->setFixedHeight(36);
    fnCol->addWidget(m_firstName);

    auto* lnCol = new QVBoxLayout();
    lnCol->addWidget(fieldLabel("LAST NAME"));
    m_lastName = new QLineEdit;
    m_lastName->setObjectName("SettingsInput");
    m_lastName->setFixedHeight(36);
    lnCol->addWidget(m_lastName);

    nameRow->addLayout(fnCol);
    nameRow->addLayout(lnCol);
    outer->addLayout(nameRow);
    outer->addSpacing(16);

    // ── Email ─────────────────────────────────────────────
    outer->addWidget(fieldLabel("EMAIL ADDRESS"));
    m_email = new QLineEdit;
    m_email->setObjectName("SettingsInput");
    m_email->setFixedHeight(36);
    outer->addWidget(m_email);
    outer->addSpacing(24);

    // ── Save button ───────────────────────────────────────
    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch();
    m_saveBtn = new QPushButton("SAVE CHANGES");
    m_saveBtn->setObjectName("PrimaryButton");
    m_saveBtn->setFixedHeight(36);
    m_saveBtn->setMinimumWidth(140);
    btnRow->addWidget(m_saveBtn);
    outer->addLayout(btnRow);

    outer->addStretch();

    connect(m_saveBtn, &QPushButton::clicked, this, &SettingsPage::onSaveProfile);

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
    auto& s = AppSettings::instance();
    s.setProfileFirstName(m_firstName->text().trimmed());
    s.setProfileLastName(m_lastName->text().trimmed());
    s.setProfileEmail(m_email->text().trimmed());

    // Visual feedback — button text flashes "SAVED ✓" for 1.5s
    m_saveBtn->setText("SAVED ✓");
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
    auto& s = AppSettings::instance();

    m_firstName->setText(s.profileFirstName());
    m_lastName->setText( s.profileLastName());
    m_email->setText(    s.profileEmail());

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
