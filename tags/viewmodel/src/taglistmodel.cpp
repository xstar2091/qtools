#include "tags/viewmodel/taglistmodel.h"

namespace tags::viewmodel {

TagListModel::TagListModel(tags::ports::ITagRepository &repository, QObject *parent)
    : QAbstractListModel(parent)
    , m_repository(repository)
{
}

int TagListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return static_cast<int>(m_tags.size());
}

QVariant TagListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_tags.size()))
        return {};

    const tags::domain::Tag &tag = m_tags.at(index.row());
    switch (role) {
    case IdRole:
        return QVariant::fromValue<qint64>(tag.id);
    case NameRole:
    case Qt::DisplayRole:
        return tag.name;
    case PositionRole:
        return tag.position;
    default:
        return {};
    }
}

QHash<int, QByteArray> TagListModel::roleNames() const
{
    return {
        { IdRole, QByteArrayLiteral("tagId") },
        { NameRole, QByteArrayLiteral("name") },
        { PositionRole, QByteArrayLiteral("position") },
    };
}

int TagListModel::count() const
{
    return static_cast<int>(m_tags.size());
}

void TagListModel::reload()
{
    beginResetModel();
    m_tags = m_repository.tags();
    endResetModel();

    emit countChanged();
}

} // namespace tags::viewmodel
