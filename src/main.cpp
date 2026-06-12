#include <QApplication>
#include <QFontDatabase>
#include <QDir>
#include <QStandardPaths>
#include "core/Database.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("AssetCore");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("YourCompany");
    
    // ── Load bundled fonts ──
    QFontDatabase::addApplicationFont(":/fonts/EBGaramond-Regular.ttf");
    QFontDatabase::addApplicationFont(":/fonts/EBGaramond-Medium.ttf");
    
    // ── Determine database path ──
    // In production: use AppDataLocation so DB persists across runs
    // In debug: use local data/ directory
    QString dbPath;
#ifdef QT_DEBUG
    dbPath = QDir::currentPath() + "/data/assets.db";
    QDir().mkpath(QDir::currentPath() + "/data");
#else
    const QString dataDir = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    dbPath = dataDir + "/assets.db";
#endif
    
    // ── Open database and run migrations ──
    auto& db = Database::instance();
    if (!db.open(dbPath)) {
        qCritical() << "FATAL: Cannot open database at" << dbPath;
        return 1;
    }
    db.runMigrations(":/migrations/001_init.sql");
    
    // ── Launch main window ──
    MainWindow window;
    window.show();
    
    return app.exec();
}