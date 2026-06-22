#!/usr/bin/env python3
"""
AssetCore — Settings page + profile dropdown patch
Touches: TopBar.h, TopBar.cpp, MainWindow.h, MainWindow.cpp
Creates: src/ui/settings/SettingsPage.h
         src/ui/settings/SettingsPage.cpp
"""
import os, sys

# ─────────────────────────────────────────────────────────────
# HELPERS
# ─────────────────────────────────────────────────────────────
def patch(path, old, new, label=""):
    with open(path) as f:
        content = f.read()
    if old not in content:
        print(f"  WARNING [{label}]: block not found verbatim in {path}")
        print(f"  First 120 chars of old:\n  {repr(old[:120])}")
        return False
    with open(path, 'w') as f:
        f.write(content.replace(old, new, 1))
    print(f"  OK [{label}]: patched {path}")
    return True

def create(path, content):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w') as f:
        f.write(content)
    print(f"  CREATED: {path}")

# ─────────────────────────────────────────────────────────────
# 1. TopBar.h  — add profileClicked signal + eventFilter decl
# ─────────────────────────────────────────────────────────────
patch(
    "src/ui/TopBar.h",
    """signals:
    void searchTextChanged(const QString& text);
    void searchSuggestionChosen(const QString& term);

private slots:
    void onTextEdited(const QString& text);
    void onDebounceTimeout();

private:
    QLabel*         m_pageTitle;
    QLineEdit*      m_searchInput;
    QLabel*         m_userBadge;
    QTimer*         m_debounceTimer;
    SearchDropdown* m_dropdown;
};""",
    """signals:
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
};""",
    "TopBar.h — add profileClicked signal"
)

# ─────────────────────────────────────────────────────────────
# 2. TopBar.cpp — add QEvent include, install eventFilter,
#                 add eventFilter implementation
# ─────────────────────────────────────────────────────────────
patch(
    "src/ui/TopBar.cpp",
    """#include "TopBar.h"
#include "components/SearchDropdown.h"
#include "../services/AssetService.h"
#include "../core/AppSettings.h"
#include <QHBoxLayout>
#include <QTimer>""",
    """#include "TopBar.h"
#include "components/SearchDropdown.h"
#include "../services/AssetService.h"
#include "../core/AppSettings.h"
#include <QHBoxLayout>
#include <QTimer>
#include <QEvent>
#include <QMouseEvent>
#include <QCursor>""",
    "TopBar.cpp — add QEvent/QMouseEvent/QCursor includes"
)

patch(
    "src/ui/TopBar.cpp",
    """    m_userBadge = new QLabel("AD", this);
    m_userBadge->setFixedSize(32, 32);
    m_userBadge->setAlignment(Qt::AlignCenter);
    m_userBadge->setStyleSheet(
        "background-color:#9FE870; color:#0D1A08;"
        "border-radius:16px; font-weight:bold; font-size:12px;");""",
    """    m_userBadge = new QLabel("AD", this);
    m_userBadge->setFixedSize(32, 32);
    m_userBadge->setAlignment(Qt::AlignCenter);
    m_userBadge->setStyleSheet(
        "background-color:#9FE870; color:#0D1A08;"
        "border-radius:16px; font-weight:bold; font-size:12px;");
    m_userBadge->setCursor(Qt::PointingHandCursor);
    m_userBadge->installEventFilter(this);""",
    "TopBar.cpp — make badge clickable"
)

patch(
    "src/ui/TopBar.cpp",
    """void TopBar::setPageTitle(const QString& title)
{
    m_pageTitle->setText(title);
}""",
    """void TopBar::setPageTitle(const QString& title)
{
    m_pageTitle->setText(title);
}

bool TopBar::eventFilter(QObject* obj, QEvent* event)
{
    if (obj == m_userBadge && event->type() == QEvent::MouseButtonPress) {
        auto* me = static_cast<QMouseEvent*>(event);
        if (me->button() == Qt::LeftButton)
            emit profileClicked();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}""",
    "TopBar.cpp — eventFilter implementation"
)

# ─────────────────────────────────────────────────────────────
# 3. MainWindow.h — add SettingsPage include forward + member
# ─────────────────────────────────────────────────────────────
patch(
    "src/ui/MainWindow.h",
    """#pragma once""",
    """#pragma once
// forward declaration — full include in .cpp
class SettingsPage;""",
    "MainWindow.h — forward declare SettingsPage"
)

patch(
    "src/ui/MainWindow.h",
    """    TopBar*          m_topBar;""",
    """    TopBar*          m_topBar;
    SettingsPage*    m_settingsPage  = nullptr;""",
    "MainWindow.h — add m_settingsPage member"
)

patch(
    "src/ui/MainWindow.h",
    """    void onKpiClicked(const QString& filterId);""",
    """    void onKpiClicked(const QString& filterId);
    void onProfileClicked();""",
    "MainWindow.h — add onProfileClicked slot"
)

# ─────────────────────────────────────────────────────────────
# 4. MainWindow.cpp — include, addWidget, titles, refresh,
#                     connect profileClicked, dropdown menu
# ─────────────────────────────────────────────────────────────
patch(
    "src/ui/MainWindow.cpp",
    """#include "reports/ReportsPage.h"
#include "../core/AppSettings.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedWidget>""",
    """#include "reports/ReportsPage.h"
#include "settings/SettingsPage.h"
#include "../core/AppSettings.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QCursor>""",
    "MainWindow.cpp — add SettingsPage + QMenu includes"
)

patch(
    "src/ui/MainWindow.cpp",
    """    m_reportsPage     = new ReportsPage(this);

    m_stack->addWidget(m_dashboardPage);
    m_stack->addWidget(m_assetListPage);
    m_stack->addWidget(m_assignmentPage);
    m_stack->addWidget(m_maintenancePage);
    m_stack->addWidget(m_reportsPage);""",
    """    m_reportsPage     = new ReportsPage(this);
    m_settingsPage    = new SettingsPage(this);

    m_stack->addWidget(m_dashboardPage);   // index 0
    m_stack->addWidget(m_assetListPage);   // index 1
    m_stack->addWidget(m_assignmentPage);  // index 2
    m_stack->addWidget(m_maintenancePage); // index 3
    m_stack->addWidget(m_reportsPage);     // index 4
    m_stack->addWidget(m_settingsPage);    // index 5""",
    "MainWindow.cpp — add SettingsPage to stack at index 5"
)

patch(
    "src/ui/MainWindow.cpp",
    """    static const QStringList titles = {
        "Dashboard","Assets","Assignments","Maintenance","Reports"
    };""",
    """    static const QStringList titles = {
        "Dashboard","Assets","Assignments","Maintenance","Reports","Settings"
    };""",
    "MainWindow.cpp — add Settings to titles list"
)

patch(
    "src/ui/MainWindow.cpp",
    """        case 4: m_reportsPage->refresh();     break;
        default: break;""",
    """        case 4: m_reportsPage->refresh();     break;
        case 5: /* SettingsPage is self-contained, no refresh needed */ break;
        default: break;""",
    "MainWindow.cpp — add index 5 to switch"
)

patch(
    "src/ui/MainWindow.cpp",
    """    connect(m_dashboardPage, &DashboardPage::kpiClicked, this, &MainWindow::onKpiClicked);""",
    """    connect(m_dashboardPage, &DashboardPage::kpiClicked, this, &MainWindow::onKpiClicked);
    connect(m_topBar, &TopBar::profileClicked, this, &MainWindow::onProfileClicked);""",
    "MainWindow.cpp — connect profileClicked"
)

patch(
    "src/ui/MainWindow.cpp",
    """void MainWindow::onKpiClicked(const QString& filterId)
{""",
    """void MainWindow::onProfileClicked()
{
    // Build a compact dropdown menu anchored below the AD badge
    QMenu menu(this);
    menu.setObjectName("ProfileMenu");

    QAction* settingsAct = menu.addAction("⚙  Settings");
    menu.addSeparator();
    QAction* aboutAct    = menu.addAction("ℹ  About AssetCore™");
    menu.addSeparator();
    QAction* quitAct     = menu.addAction("⏻  Quit");

    connect(settingsAct, &QAction::triggered, this, [this]() {
        m_sidebar->setActiveIndex(5);
        onPageChanged(5);
    });
    connect(aboutAct, &QAction::triggered, this, []() {
        // placeholder — wire to QMessageBox in a later pass
    });
    connect(quitAct, &QAction::triggered, qApp, &QApplication::quit);

    // Position menu at bottom-right of the topbar (below the badge)
    const QPoint pos = m_topBar->mapToGlobal(
        QPoint(m_topBar->width() - 160, m_topBar->height()));
    menu.exec(pos);
}

void MainWindow::onKpiClicked(const QString& filterId)
{""",
    "MainWindow.cpp — add onProfileClicked with dropdown menu"
)

# ─────────────────────────────────────────────────────────────
# 5. Create src/ui/settings/SettingsPage.h
# ─────────────────────────────────────────────────────────────
create("src/ui/settings/SettingsPage.h", """\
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

private:
    // ── Layout ──────────────────────────────────────────────
    QListWidget*    m_menu;
    QStackedWidget* m_content;

    // ── Account Preferences panel ────────────────────────────
    QLineEdit*  m_firstName;
    QLineEdit*  m_lastName;
    QLineEdit*  m_email;
    QPushButton* m_saveBtn;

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
    void applyTheme(const QString& theme);

    static QLabel* sectionTitle(const QString& text);
    static QLabel* fieldLabel(const QString& text);
};
""")

# ─────────────────────────────────────────────────────────────
# 6. Create src/ui/settings/SettingsPage.cpp
# ─────────────────────────────────────────────────────────────
create("src/ui/settings/SettingsPage.cpp", """\
#include "SettingsPage.h"
#include "../../core/AppSettings.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QApplication>
#include <QFile>
#include <QFrame>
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

    // Section items — icons are Unicode, no resource dependency
    const QStringList sections = {
        "  ⚙   Account",
        "  🔔  Notifications",
        "  🎨  Appearance"
    };
    for (const auto& s : sections) {
        auto* item = new QListWidgetItem(s, m_menu);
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
        s.m_settings.setValue("notify/maintenance", m_notifyMaintenance->isChecked());
        s.m_settings.setValue("notify/assignment",  m_notifyAssignment->isChecked());
        s.m_settings.setValue("notify/reports",     m_notifyReports->isChecked());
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
    s.m_settings.setValue("profile/firstName", m_firstName->text().trimmed());
    s.m_settings.setValue("profile/lastName",  m_lastName->text().trimmed());
    s.m_settings.setValue("profile/email",     m_email->text().trimmed());
    s.m_settings.sync();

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

    m_firstName->setText(s.m_settings.value("profile/firstName", "").toString());
    m_lastName->setText( s.m_settings.value("profile/lastName",  "").toString());
    m_email->setText(    s.m_settings.value("profile/email",     "").toString());

    m_notifyMaintenance->setChecked(s.m_settings.value("notify/maintenance", true).toBool());
    m_notifyAssignment->setChecked( s.m_settings.value("notify/assignment",  true).toBool());
    m_notifyReports->setChecked(    s.m_settings.value("notify/reports",     false).toBool());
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
""")

print("\nAll patches applied. Next step:")
print("  cmake --build build/debug --parallel 2>&1 | tail -30")
