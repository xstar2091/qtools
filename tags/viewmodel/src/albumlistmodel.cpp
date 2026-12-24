#include "tags/viewmodel/albumlistmodel.h"

#include <QDir>
#include <QtConcurrent/QtConcurrentRun>

namespace tags::viewmodel {

AlbumListModel::AlbumListModel(tags::ports::IAlbumRepository &repository, QObject *parent)
    : QAbstractListModel(parent)
    , m_repository(repository)
{
    connect(&m_watcher, &QFutureWatcherBase::finished, this, [this]() {
        applyAlbums(m_watcher.result());
    });
}

int AlbumListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return static_cast<int>(m_albums.size());
}

QVariant AlbumListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_albums.size()))
        return {};

    const tags::domain::Album &album = m_albums.at(index.row());
    switch (role) {
    case IdRole:
        return QVariant::fromValue<qint64>(album.id);
    case NameRole:
    case Qt::DisplayRole:
        return album.name;
    case SerialRole:
        return album.serial;
    case FileRole:
        return resolve(album.file);
    case CoverRole:
        return resolve(album.cover);
    case PositionRole:
        return album.position;
    default:
        return {};
    }
}

QHash<int, QByteArray> AlbumListModel::roleNames() const
{
    return {
        { IdRole, QByteArrayLiteral("albumId") },
        { NameRole, QByteArrayLiteral("name") },
        { SerialRole, QByteArrayLiteral("serial") },
        { FileRole, QByteArrayLiteral("fileUrl") },
        { CoverRole, QByteArrayLiteral("coverUrl") },
        { PositionRole, QByteArrayLiteral("position") },
    };
}

int AlbumListModel::count() const
{
    return static_cast<int>(m_albums.size());
}

QString AlbumListModel::basePath() const
{
    return m_basePath;
}

void AlbumListModel::setBasePath(const QString &path)
{
    if (m_basePath == path)
        return;

    m_basePath = path;
    emit basePathChanged();

    // 基准目录变了，已解析出的 file/cover 路径也要刷新
    if (!m_albums.isEmpty()) {
        emit dataChanged(index(0), index(static_cast<int>(m_albums.size()) - 1),
                         { FileRole, CoverRole });
    }
}

void AlbumListModel::reload()
{
    if (m_watcher.isRunning())
        return;

    // 数据库读取放到后台线程，避免阻塞 UI；仓储对象的生命周期长于模型
    m_watcher.setFuture(QtConcurrent::run([repository = &m_repository]() {
        return repository->albums();
    }));
}

void AlbumListModel::applyAlbums(const QList<tags::domain::Album> &albums)
{
    beginResetModel();
    m_albums = albums;
    endResetModel();

    emit countChanged();
}

QUrl AlbumListModel::resolve(const QString &relativePath) const
{
    if (relativePath.isEmpty())
        return {};

    // 兼容 Windows 风格的分隔符：模板库由 WPF 程序生成
    QString path = relativePath;
    path.replace(QLatin1Char('\\'), QLatin1Char('/'));

    if (QDir::isAbsolutePath(path))
        return QUrl::fromLocalFile(path);

    return QUrl::fromLocalFile(QDir(m_basePath).filePath(path));
}

} // namespace tags::viewmodel
