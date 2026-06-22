#include "AboutDialog.h"
#include <QMouseEvent>
#include <QKeyEvent>
#include <QFrame>

AboutDialog::AboutDialog(QWidget* parent) : QDialog(parent)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setModal(true);
    setFixedSize(480, 520);
    setStyleSheet("background-color: #2A2E2A; border: 1px solid #3A3E3A; border-radius: 12px;");

    setupUi();
}

void AboutDialog::setupUi()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 40, 32, 32);
    layout->setSpacing(0);

    // 1. Logo area
    auto* logoLabel = new QLabel("AssetCore™", this);
    logoLabel->setObjectName("AboutLogo");
    logoLabel->setStyleSheet("font-family: 'EB Garamond'; font-size: 28px; color: #9FE870; border: none;");
    layout->addWidget(logoLabel, 0, Qt::AlignCenter);

    auto* subLabel = new QLabel("Enterprise Asset Management", this);
    subLabel->setStyleSheet("color: #A0A49E; font-size: 12px; border: none;");
    layout->addWidget(subLabel, 0, Qt::AlignCenter);

    auto* versionLabel = new QLabel("v1.0.0 — Beta", this);
    versionLabel->setStyleSheet("color: #6B7068; font-size: 10px; border: none; margin-top: 4px;");
    layout->addWidget(versionLabel, 0, Qt::AlignCenter);

    auto* divider1 = new QFrame(this);
    divider1->setFrameShape(QFrame::HLine);
    divider1->setStyleSheet("background: #3A3E3A; max-height: 1px; margin: 20px 0; border: none;");
    layout->addWidget(divider1);

    // 2. Current Features
    auto* featuresTitle = new QLabel("CURRENT FEATURES", this);
    featuresTitle->setStyleSheet("color: #9FE870; font-size: 11px; font-weight: bold; letter-spacing: 1.5px; border: none;");
    layout->addWidget(featuresTitle);

    const QStringList features = {
        "• Asset tracking and lifecycle management",
        "• Category-based asset organisation",
        "• Assignment tracking per employee",
        "• Maintenance log and scheduling",
        "• Value distribution analytics",
        "• Status breakdown visualisation",
        "• PDF and CSV report export",
        "• Persistent user preferences"
    };
    for (const auto& f : features) {
        layout->addWidget(createFeatureItem(f));
    }

    auto* divider2 = new QFrame(this);
    divider2->setFrameShape(QFrame::HLine);
    divider2->setStyleSheet("background: #3A3E3A; max-height: 1px; margin: 20px 0; border: none;");
    layout->addWidget(divider2);

    // 3. Coming Soon
    auto* soonTitle = new QLabel("COMING SOON", this);
    soonTitle->setStyleSheet("color: #E8A030; font-size: 11px; font-weight: bold; letter-spacing: 1.5px; border: none;");
    layout->addWidget(soonTitle);

    const QStringList soon = {
        "• Role-based access control",
        "• Email notification system",
        "• Asset QR code generation",
        "• Bulk import via CSV"
    };
    for (const auto& s : soon) {
        layout->addWidget(createComingSoonItem(s));
    }

    layout->addStretch();

    auto* divider3 = new QFrame(this);
    divider3->setFrameShape(QFrame::HLine);
    divider3->setStyleSheet("background: #3A3E3A; max-height: 1px; margin: 20px 0; border: none;");
    layout->addWidget(divider3);

    // 4. Footer
    auto* footer1 = new QLabel("Built with Qt 6.5.3 · C++17 · SQLite", this);
    footer1->setStyleSheet("color: #6B7068; font-size: 10px; border: none;");
    layout->addWidget(footer1, 0, Qt::AlignCenter);

    auto* footer2 = new QLabel("© 2026 AssetCore™. All rights reserved.", this);
    footer2->setStyleSheet("color: #6B7068; font-size: 10px; border: none;");
    layout->addWidget(footer2, 0, Qt::AlignCenter);

    auto* closeBtn = new QPushButton("CLOSE", this);
    closeBtn->setObjectName("PrimaryButton");
    closeBtn->setFixedWidth(120);
    closeBtn->setCursor(Qt::PointingHandCursor);
    layout->addSpacing(16);
    layout->addWidget(closeBtn, 0, Qt::AlignCenter);

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}

QLabel* AboutDialog::createFeatureItem(const QString& text)
{
    auto* l = new QLabel(text, this);
    l->setStyleSheet("color: #C8CCC4; font-size: 12px; border: none; padding-left: 4px;");
    return l;
}

QLabel* AboutDialog::createComingSoonItem(const QString& text)
{
    auto* l = new QLabel(text, this);
    l->setStyleSheet("color: #6B7068; font-size: 12px; font-style: italic; border: none; padding-left: 4px;");
    return l;
}

void AboutDialog::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        // Close if click is outside the dialog content area (though we are fixed size, 
        // usually this logic is for larger overlays, but for a simple frameless 
        // we can just allow ESC or Close button).
    }
    QDialog::mousePressEvent(event);
}

void AboutDialog::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        accept();
    } else {
        QDialog::keyPressEvent(event);
    }
}
