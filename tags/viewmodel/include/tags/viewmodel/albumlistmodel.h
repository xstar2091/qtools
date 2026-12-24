#pragma once

#include <QAbstractListModel>
#include <QFutureWatcher>
#include <QHash>
#include <QList>
#include <QUrl>

#include "tags/domain/album.h"
#include "tags/ports/ialbumrepository.h"

namespace tags::viewmodel {

// 把相册仓储适配成 QML 可直接绑定使用的列表模型，数据在后台线程读取
class AlbumListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString basePath READ basePath WRITE setBasePath NOTIFY basePathChanged)

public:
    enum Role {
        IdRole = Qt::UserRole + 1,
        NameRole,
        SerialRole,
        FileRole,
        CoverRole,
        PositionRole,
    };
    Q_ENUM(Role)

    explicit AlbumListModel(tags::ports::IAlbumRepository &repository, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;

    // 相对路径的基准目录（即打开的 .tags 文件所在目录），file/cover 相对它解析
    QString basePath() const;
    void setBasePath(const QString &path);

public slots:
    void reload();

signals:
    void countChanged();
    void basePathChanged();

private:
    void applyAlbums(const QList<tags::domain::Album> &albums);
    QUrl resolve(const QString &relativePath) const;

    tags::ports::IAlbumRepository &m_repository;
    QList<tags::domain::Album> m_albums;
    QString m_basePath;
    QFutureWatcher<QList<tags::domain::Album>> m_watcher;
};

} // namespace tags::viewmodel
