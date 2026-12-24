#include "databasecontroller.h"

#include <QFileInfo>

#include "tags/adapters/sqlitealbumrepository.h"
#include "tags/viewmodel/albumlistmodel.h"

DatabaseController::DatabaseController(tags::sqlite::SqliteAlbumRepository &albumRepository,
                                       tags::viewmodel::AlbumListModel &albumModel,
                                       QObject *parent)
    : QObject(parent)
    , m_albumRepository(albumRepository)
    , m_albumModel(albumModel)
{
}

void DatabaseController::openDatabase(const QUrl &url)
{
    const QString path = url.toLocalFile();

    m_albumRepository.setDatabasePath(path);
    // file/cover 是相对路径，基准目录换成新数据文件所在目录
    m_albumModel.setBasePath(QFileInfo(path).absolutePath());
    m_albumModel.reload();
}
