#include <QApplication>
#include <QFontDatabase>
#include <QDir>
#include <QStandardPaths>
#include <QDebug>
#include <QFont>
#include "core/database.h"
#include "core/seed_database.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Asset Core™");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("YourCompany");

    // Fonts -- fail silently if not bundled yet
    QFontDatabase::addApplicationFont(":/fonts/ITCGaramondStd-BkCondIta.ttf");
    QFontDatabase::addApplicationFont(":/fonts/ITCGaramondStd-LtNarrow.ttf");

    // Set application-wide font
    QFont appFont("ITCGaramondStd");
    appFont.setPointSize(14);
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

    MainWindow window;
    window.show();

    return app.exec();
}
