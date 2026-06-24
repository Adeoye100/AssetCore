#include <QApplication>
#include <QFontDatabase>
#include <QDir>
#include <QStandardPaths>
#include <QDebug>
#include <QFont>
#include <QFile>
#include "core/database.h"
#include "core/seed_database.h"
#include "core/AppSettings.h"
#include "ui/MainWindow.h"
#include "ui/auth/LoginWindow.h"
#include "services/AuthService.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Asset Core™");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("YourCompany");

    // Fonts
    // ITC Garamond Std — display/heading font
    QFontDatabase::addApplicationFont(":/fonts/ITCGaramondStd-LtCond.ttf");
    QFontDatabase::addApplicationFont(":/fonts/ITCGaramondStd-LtNarrow.ttf");
    QFontDatabase::addApplicationFont(":/fonts/ITCGaramondStd-BkCondIta.ttf");
    QFontDatabase::addApplicationFont(":/fonts/ITCGaramondStd-BkNarrow.ttf");
    // Poppins — UI body font (all weights)
    QFontDatabase::addApplicationFont(":/fonts/Poppins-Regular.ttf");
    QFontDatabase::addApplicationFont(":/fonts/Poppins-Medium.ttf");
    QFontDatabase::addApplicationFont(":/fonts/Poppins-SemiBold.ttf");
    QFontDatabase::addApplicationFont(":/fonts/Poppins-Bold.ttf");
    QFontDatabase::addApplicationFont(":/fonts/Poppins-Light.ttf");
    // DEBUG — print registered font families
    for (const QString& fam : QFontDatabase::families())
        if (fam.contains("Garamond",Qt::CaseInsensitive)||
            fam.contains("Poppins",Qt::CaseInsensitive)||
            fam.contains("ITC",Qt::CaseInsensitive))
            qDebug() << "FONT REGISTERED:" << fam;

    // Set application-wide UI font (Helvetica Neue fallback)
    QFont appFont("Helvetica Neue");
    if (!QFontInfo(appFont).exactMatch()) {
        appFont.setFamily("sans-serif");
    }
    appFont.setPointSize(13);
    app.setFont(appFont);

    // DB path strategy:
    //   Debug:   <build_dir>/data/assets.db
    //            Qt Creator runs binary from build dir, so this works.
    //   Release: OS app data directory -- persists across runs.
    QString dbPath;
#ifdef QT_DEBUG
    const QString dataDir = QDir::currentPath() + "/data";
    QDir().mkpath(dataDir);
    dbPath = dataDir + "/assets.db";
    qDebug() << "DEBUG -- DB path:" << dbPath;
#else
    const QString releaseDir = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation);
    QDir().mkpath(releaseDir);
    dbPath = releaseDir + "/assets.db";
#endif

    // Open database -- creates file if it does not exist
    auto& db = Database::instance();
    if (!db.open(dbPath)) {
        qCritical() << "FATAL: Cannot open database at" << dbPath;
        return 1;
    }

    // Create tables -- idempotent, safe to call every launch
    if (!db.initSchema()) {
        qCritical() << "FATAL: Schema initialisation failed.";
        return 1;
    }

#ifdef QT_DEBUG
    // Seed demo data only if tables are empty -- called once
    seedDemoData();
#endif

    // Load and apply saved theme
    QString theme = AppSettings::instance().theme();
    if (theme.isEmpty()) theme = "dark";
    QFile f(theme == "dark" ? ":/styles/dark.qss" : ":/styles/light.qss");
    if (f.open(QFile::ReadOnly)) {
        app.setStyleSheet(QString::fromUtf8(f.readAll()));
        f.close();
    }

    AuthService::ensureDefaultAdmin();

    LoginWindow login;
    if (login.exec() != QDialog::Accepted)
        return 0;

    MainWindow window;
    window.show();

    return app.exec();
}
