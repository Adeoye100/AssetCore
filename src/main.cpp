#include <QApplication>
#include <QFontDatabase>
#include <QDir>
#include <QStandardPaths>
#include "core/database.h"
#include "core/seed_database.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("AssetCore");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("YourCompany");

    QFontDatabase::addApplicationFont(":/fonts/EBGaramond-Regular.ttf");
    QFontDatabase::addApplicationFont(":/fonts/EBGaramond-Medium.ttf");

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

    auto& db = Database::instance();
    if (!db.open(dbPath)) {
        qCritical() << "FATAL: Cannot open database at" << dbPath;
        return 1;
    }

    db.initSchema();   // create tables if they don't exist

#ifdef QT_DEBUG
    seedDemoData();    // insert demo rows if tables are empty
#endif

    MainWindow window;
    window.show();

    return app.exec();
}
