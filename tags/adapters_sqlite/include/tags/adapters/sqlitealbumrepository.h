#pragma once

#include <QMutex>
#include <QString>

#include "tags/ports/ialbumrepository.h"

namespace tags::sqlite {

// SQLite 版相册仓储：每次查询使用独立的数据库连接，可安全地在后台线程调用
class SqliteAlbumRepository final : public tags::ports::IAlbumRepository
{
public:
    explicit SqliteAlbumRepository(const QString &databasePath);

    QList<tags::domain::Album> albums() override;

    // 切换数据文件（打开另一个 .tags 文件时使用）
    void setDatabasePath(const QString &databasePath);

private:
    mutable QMutex m_pathMutex; // 保护 m_databasePath：主线程切换路径时后台线程可能正在读取
    QString m_databasePath;
};

} // namespace tags::sqlite
