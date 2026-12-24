#pragma once

#include <QObject>
#include <QUrl>

namespace tags::sqlite {
class SqliteAlbumRepository;
}

namespace tags::viewmodel {
class AlbumListModel;
}

// 供 QML 调用的组装层控制器：打开新的数据文件后切换数据源并刷新列表
class DatabaseController : public QObject
{
    Q_OBJECT

public:
    DatabaseController(tags::sqlite::SqliteAlbumRepository &albumRepository,
                       tags::viewmodel::AlbumListModel &albumModel,
                       QObject *parent = nullptr);

    Q_INVOKABLE void openDatabase(const QUrl &url);

private:
    tags::sqlite::SqliteAlbumRepository &m_albumRepository;
    tags::viewmodel::AlbumListModel &m_albumModel;
};
