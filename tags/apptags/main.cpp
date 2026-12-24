#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>

#include "databasecontroller.h"
#include "filehelper.h"
#include "tags/adapters/sqlitealbumrepository.h"
#include "tags/adapters/sqlitetagrepository.h"
#include "tags/viewmodel/albumlistmodel.h"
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

    // 相册列表：file/cover 为相对路径，基准目录即数据文件所在目录
    tags::sqlite::SqliteAlbumRepository albumRepository(databasePath);
    tags::viewmodel::AlbumListModel albumModel(albumRepository);
    albumModel.setBasePath(QFileInfo(databasePath).absolutePath());
    albumModel.reload();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("tagModel"), &tagModel);
    engine.rootContext()->setContextProperty(QStringLiteral("albumModel"), &albumModel);

    // 新建数据文件时使用：文件存在性校验 + 默认文件名（用户目录下的 db.tags）
    FileHelper fileHelper;
    engine.rootContext()->setContextProperty(QStringLiteral("fileHelper"), &fileHelper);

    // 打开数据文件时使用：切换数据源、基准目录并刷新相册列表
    DatabaseController databaseController(albumRepository, albumModel);
    engine.rootContext()->setContextProperty(QStringLiteral("databaseController"), &databaseController);

    engine.rootContext()->setContextProperty(
        QStringLiteral("defaultCreateFile"),
        QUrl::fromLocalFile(dataDir + QStringLiteral("/db.tags")));

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("tags", "Main");

    return QGuiApplication::exec();
}
