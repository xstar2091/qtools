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

std::vector<tags::domain::Tag> SqliteTagRepository::tags()
{
    std::vector<tags::domain::Tag> result;

    QSqlQuery query(m_db);
    if (!query.exec(QStringLiteral("SELECT id, name, color FROM tags ORDER BY name")))
        return result;

    while (query.next()) {
        tags::domain::Tag tag;
        tag.id = query.value(0).toLongLong();
        tag.name = query.value(1).toString().toStdString();
        tag.color = query.value(2).toString().toStdString();
        result.push_back(std::move(tag));
    }
    return result;
}

bool SqliteTagRepository::add(tags::domain::Tag &tag)
{
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("INSERT INTO tags(name, color) VALUES(?, ?)"));
    query.addBindValue(QString::fromStdString(tag.name));
    query.addBindValue(QString::fromStdString(tag.color));

    if (!query.exec())
        return false;

    tag.id = query.lastInsertId().toLongLong();
    return true;
}

bool SqliteTagRepository::update(const tags::domain::Tag &tag)
{
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("UPDATE tags SET name = ?, color = ? WHERE id = ?"));
    query.addBindValue(QString::fromStdString(tag.name));
    query.addBindValue(QString::fromStdString(tag.color));
    query.addBindValue(QVariant::fromValue<qint64>(tag.id));

    return query.exec();
}

bool SqliteTagRepository::remove(std::int64_t id)
{
    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("DELETE FROM tags WHERE id = ?"));
    query.addBindValue(QVariant::fromValue<qint64>(id));

    return query.exec();
}

bool SqliteTagRepository::createSchema()
{
    QSqlQuery query(m_db);
    return query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS tags ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " name TEXT NOT NULL UNIQUE,"
        " color TEXT NOT NULL DEFAULT '#808080')"));
}

} // namespace tags::sqlite
