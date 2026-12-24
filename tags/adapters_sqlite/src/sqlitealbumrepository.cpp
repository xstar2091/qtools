#include "tags/adapters/sqlitealbumrepository.h"

#include <QAtomicInteger>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>

namespace tags::sqlite {

namespace {

// QSqlDatabase 的连接不能跨线程使用，因此每次查询开一个独立连接
QString nextConnectionName()
{
    static QAtomicInteger<quint64> counter = 0;
    return QStringLiteral("album-%1").arg(counter.fetchAndAddRelaxed(1));
}

} // namespace

SqliteAlbumRepository::SqliteAlbumRepository(const QString &databasePath)
    : m_databasePath(databasePath)
{
}

void SqliteAlbumRepository::setDatabasePath(const QString &databasePath)
{
    QMutexLocker locker(&m_pathMutex);
    m_databasePath = databasePath;
}

QList<tags::domain::Album> SqliteAlbumRepository::albums()
{
    QList<tags::domain::Album> result;

    QString databasePath;
    {
        QMutexLocker locker(&m_pathMutex);
        databasePath = m_databasePath;
    }

    const QString connectionName = nextConnectionName();
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), connectionName);
        db.setDatabaseName(databasePath);
        if (!db.open()) {
            QSqlDatabase::removeDatabase(connectionName);
            return result;
        }

        QSqlQuery query(db);
        if (query.exec(QStringLiteral(
                "SELECT id, name, serial, file, cover, position FROM album ORDER BY position, name"))) {
            while (query.next()) {
                tags::domain::Album album;
                album.id = query.value(0).toLongLong();
                album.name = query.value(1).toString();
                album.serial = query.value(2).toString();
                album.file = query.value(3).toString();
                album.cover = query.value(4).toString();
                album.position = query.value(5).toInt();
                result.append(album);
            }
        }

        db.close();
    }
    // 连接对象都已析构后才能移除，避免“连接仍在使用”警告
    QSqlDatabase::removeDatabase(connectionName);

    return result;
}

} // namespace tags::sqlite
