#include "tags/adapters/sqlitetagrepository.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace tags::sqlite {

SqliteTagRepository::SqliteTagRepository(const QString &databasePath)
{
    m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"));
    m_db.setDatabaseName(databasePath);

    if (m_db.open())
        createSchema();
}

SqliteTagRepository::~SqliteTagRepository()
{
    const QString connectionName = m_db.connectionName();
    m_db.close();
    m_db = QSqlDatabase(); // 先释放引用，避免 removeDatabase 的“连接仍在使用”警告
    QSqlDatabase::removeDatabase(connectionName);
}

bool SqliteTagRepository::isOpen() const
{
    return m_db.isOpen();
}

QList<tags::domain::Tag> SqliteTagRepository::tags()
{
    QList<tags::domain::Tag> result;

    QSqlQuery query(m_db);
    if (!query.exec(QStringLiteral("SELECT id, name, position FROM tag ORDER BY position, name")))
        return result;

    while (query.next()) {
        tags::domain::Tag tag;
        tag.id = query.value(0).toLongLong();
        tag.name = query.value(1).toString();
        tag.position = query.value(2).toInt();
        result.append(tag);
    }
    return result;
}

bool SqliteTagRepository::add(tags::domain::Tag &tag)
{
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("INSERT INTO tag(name, position) VALUES(?, ?)"));
    query.addBindValue(tag.name);
    query.addBindValue(tag.position);

    if (!query.exec())
        return false;

    tag.id = query.lastInsertId().toLongLong();
    return true;
}

bool SqliteTagRepository::update(const tags::domain::Tag &tag)
{
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("UPDATE tag SET name = ?, position = ? WHERE id = ?"));
    query.addBindValue(tag.name);
    query.addBindValue(tag.position);
    query.addBindValue(QVariant::fromValue<qint64>(tag.id));

    return query.exec();
}

bool SqliteTagRepository::remove(qint64 id)
{
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("DELETE FROM tag WHERE id = ?"));
    query.addBindValue(QVariant::fromValue<qint64>(id));

    return query.exec();
}

bool SqliteTagRepository::createSchema()
{
    QSqlQuery query(m_db);
    return query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS tag ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " name TEXT NOT NULL,"
        " position INTEGER NOT NULL DEFAULT 0)"));
}

} // namespace tags::sqlite
