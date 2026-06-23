#include "LoginWindow.h"
#include "../../services/AuthService.h"
#include "../../core/Session.h"

#include <QPainter>
#include <QLinearGradient>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QKeyEvent>

// ── Green architectural left panel (pure QPainter — no image asset needed)
class ArchPanel : public QWidget {
public:
    explicit ArchPanel(QWidget* p = nullptr) : QWidget(p) { setFixedWidth(300); }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(), QColor(0x16, 0x33, 0x00));

        // Subtle grid evoking a glass-curtain-wall facade
        p.setPen(QPen(QColor(0x9F, 0xE8, 0x70, 20), 1));
        for (int y = 0; y < height(); y += 22) p.drawLine(0, y, width(), y);
        for (int x = 0; x < width(); x += 14) p.drawLine(x, 0, x, height());

        // Vertical light column
        QLinearGradient col(width()*0.3f, 0, width()*0.55f, 0);
        col.setColorAt(0,   QColor(0x1E, 0x44, 0x05, 0));
        col.setColorAt(0.5, QColor(0x1E, 0x44, 0x05, 70));
        col.setColorAt(1,   QColor(0x1E, 0x44, 0x05, 0));
        p.fillRect(rect(), col);

        // Bottom fade for text legibility
        QLinearGradient fade(0, height()*0.5, 0, height());
        fade.setColorAt(0, QColor(0, 0, 0, 0));
        fade.setColorAt(1, QColor(0, 0, 0, 210));
        p.fillRect(rect(), fade);
    }
};

// ── Constructor
LoginWindow::LoginWindow(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("AssetCore  —  Sign In");
    setFixedSize(820, 520);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setupUi();
}

void LoginWindow::setupUi()
{
    auto* root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // ──────────── LEFT PANEL ────────────
    auto* arch = new ArchPanel(this);
    auto* leftLay = new QVBoxLayout(arch);
    leftLay->setContentsMargins(32, 40, 32, 40);

    auto* logoMark = new QLabel("AssetCore™", arch);
    logoMark->setStyleSheet(
        "color:#9FE870; font-size:22px; font-weight:bold; letter-spacing:5px;");
    auto* logoSub = new QLabel("COMPANY ASSET MANAGEMENT SOFTWARE", arch);
    logoSub->setStyleSheet("color:#9FE870; font-size:8px; letter-spacing:3px;");

    leftLay->addWidget(logoMark);
    leftLay->addWidget(logoSub);
    leftLay->addStretch();

    auto* tagline = new QLabel("Global\nStewardship.", arch);
    tagline->setStyleSheet(
        "color:#FFFFFF; font-size:26px; font-weight:bold;");
    auto* tagSub = new QLabel(
        "Authoritative asset tracking for enterprise\n"
        "operations, delivering clarity and\n"
        "accountability across borders.", arch);
    tagSub->setStyleSheet("color:#7A7C7A; font-size:11px;");
    tagSub->setWordWrap(true);

    leftLay->addWidget(tagline);
    leftLay->addSpacing(10);
    leftLay->addWidget(tagSub);

    // ──────────── RIGHT PANEL ────────────
    auto* right = new QWidget(this);
    right->setStyleSheet("background-color:#1A1C1A;");
    auto* rightLay = new QVBoxLayout(right);
    rightLay->setAlignment(Qt::AlignCenter);

    // Form card
    auto* card = new QFrame(right);
    card->setFixedWidth(360);
    card->setStyleSheet(
        "QFrame{"
        "  background-color:#242624;"
        "  border-radius:8px;"
        "  border:1px solid #353735;"
        "}");
    auto* cardLay = new QVBoxLayout(card);
    cardLay->setContentsMargins(32, 28, 32, 28);
    cardLay->setSpacing(0);

    // Card header
    auto* cLogo = new QLabel("AssetCore™", card);
    cLogo->setStyleSheet(
        "color:#9FE870; font-size:16px; font-weight:bold; "
        "letter-spacing:4px; border:none;");
    auto* cSub = new QLabel("COMPANY ASSET MANAGEMENT SOFTWARE", card);
    cSub->setStyleSheet("color:#5A5C5A; font-size:8px; letter-spacing:2px; border:none;");

    auto* title = new QLabel("Secure Sign In", card);
    title->setStyleSheet(
        "color:#F5F5F5; font-size:18px; font-weight:bold; "
        "margin-top:16px; margin-bottom:2px; border:none;");
    auto* subtitle = new QLabel("Enter your credentials to access the asset registry.", card);
    subtitle->setStyleSheet("color:#6A6C6A; font-size:11px; border:none;");
    subtitle->setWordWrap(true);

    // Email
    auto* emailLbl = new QLabel("WORK EMAIL", card);
    emailLbl->setStyleSheet(
        "color:#7A7C7A; font-size:10px; letter-spacing:1px; "
        "margin-top:20px; margin-bottom:4px; border:none;");
    m_email = new QLineEdit(card);
    m_email->setPlaceholderText("operations@company.com");
    m_email->setFixedHeight(40);
    m_email->setStyleSheet(
        "QLineEdit{"
        "  background:#2A2C2A; border:1px solid #3A3C3A;"
        "  border-radius:4px; color:#F5F5F5;"
        "  padding:0 12px; font-size:13px;"
        "}"
        "QLineEdit:focus{ border-color:#9FE870; }");

    // Password
    auto* pwdLbl = new QLabel("PASSWORD", card);
    pwdLbl->setStyleSheet(
        "color:#7A7C7A; font-size:10px; letter-spacing:1px; "
        "margin-top:12px; margin-bottom:4px; border:none;");

    auto* pwdRow = new QHBoxLayout;
    pwdRow->setSpacing(0);
    m_password = new QLineEdit(card);
    m_password->setPlaceholderText("Password");
    m_password->setEchoMode(QLineEdit::Password);
    m_password->setFixedHeight(40);
    m_password->setStyleSheet(
        "QLineEdit{"
        "  background:#2A2C2A; border:1px solid #3A3C3A;"
        "  border-right:none; border-radius:4px 0 0 4px;"
        "  color:#F5F5F5; padding:0 12px; font-size:13px;"
        "}"
        "QLineEdit:focus{ border-color:#9FE870; }");

    m_eyeBtn = new QPushButton("show", card);
    m_eyeBtn->setFixedSize(52, 40);
    m_eyeBtn->setCursor(Qt::PointingHandCursor);
    m_eyeBtn->setStyleSheet(
        "QPushButton{"
        "  background:#2A2C2A; border:1px solid #3A3C3A;"
        "  border-left:none; border-radius:0 4px 4px 0;"
        "  color:#6A6C6A; font-size:10px; letter-spacing:1px;"
        "}"
        "QPushButton:hover{ color:#9FE870; }");
    connect(m_eyeBtn, &QPushButton::clicked, this, &LoginWindow::onTogglePassword);

    pwdRow->addWidget(m_password, 1);
    pwdRow->addWidget(m_eyeBtn);

    // Error
    m_error = new QLabel(card);
    m_error->setStyleSheet(
        "color:#E87070; font-size:11px; margin-top:6px; border:none;");
    m_error->setWordWrap(true);
    m_error->setVisible(false);

    // Sign In button
    m_signIn = new QPushButton("SIGN IN", card);
    m_signIn->setFixedHeight(44);
    m_signIn->setCursor(Qt::PointingHandCursor);
    m_signIn->setStyleSheet(
        "QPushButton{"
        "  background:#9FE870; color:#000000; border-radius:4px;"
        "  font-size:13px; font-weight:bold; border:none;"
        "  margin-top:20px;"
        "}"
        "QPushButton:hover  { background:#B0F080; }"
        "QPushButton:pressed{ background:#88C860; }");

    // Footer
    auto* footer = new QLabel(
        "Protected by Enterprise SSO.   Need access? Contact IT Support.", card);
    footer->setStyleSheet(
        "color:#3A3C3A; font-size:10px; border:none; margin-top:16px;");
    footer->setAlignment(Qt::AlignCenter);
    footer->setWordWrap(true);

    cardLay->addWidget(cLogo);
    cardLay->addWidget(cSub);
    cardLay->addWidget(title);
    cardLay->addWidget(subtitle);
    cardLay->addWidget(emailLbl);
    cardLay->addWidget(m_email);
    cardLay->addWidget(pwdLbl);
    cardLay->addLayout(pwdRow);
    cardLay->addWidget(m_error);
    cardLay->addWidget(m_signIn);
    cardLay->addWidget(footer);

    rightLay->addWidget(card, 0, Qt::AlignCenter);

    root->addWidget(arch);
    root->addWidget(right, 1);

    // Connections
    connect(m_signIn,  &QPushButton::clicked,     this, &LoginWindow::onSignIn);
    connect(m_password,&QLineEdit::returnPressed,  this, &LoginWindow::onSignIn);
    connect(m_email,   &QLineEdit::returnPressed,  m_password, QOverload<>::of(&QWidget::setFocus));
}

void LoginWindow::onSignIn()
{
    m_error->setVisible(false);
    const QString email = m_email->text().trimmed();
    const QString pwd   = m_password->text();

    if (email.isEmpty() || pwd.isEmpty()) {
        m_error->setText("Please enter your email and password.");
        m_error->setVisible(true);
        return;
    }

    UserSession session;
    if (AuthService::login(email, pwd, session)) {
        accept();   // QDialog::Accepted — lets main.cpp open MainWindow
    } else {
        m_error->setText("Invalid email or password. Please try again.");
        m_error->setVisible(true);
        m_password->clear();
        m_password->setFocus();
    }
}

void LoginWindow::onTogglePassword()
{
    m_pwdVis = !m_pwdVis;
    m_password->setEchoMode(m_pwdVis ? QLineEdit::Normal : QLineEdit::Password);
    m_eyeBtn->setText(m_pwdVis ? "hide" : "show");
}
