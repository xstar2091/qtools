#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>

#include "tags/adapters/sqlitetagrepository.h"
#include "tags/viewmodel/taglistmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("tags"));
    QCoreApplication::setApplicationName(QStringLiteral("tags"));

    // 组装处：在这里决定用哪个实现填充 ports 中的抽象
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);

    // 首次启动用内嵌的模板库初始化，之后只读写用户目录下的副本
    const QString databasePath = dataDir + QStringLiteral("/tags.db");
    if (!QFile::exists(databasePath))
        QFile::copy(QStringLiteral(":/template.db.tags"), databasePath);

    tags::sqlite::SqliteTagRepository repository(databasePath);
    tags::viewmodel::TagListModel tagModel(repository);
    tagModel.reload();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("tagModel"), &tagModel);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("tags", "Main");

    return QGuiApplication::exec();
}
