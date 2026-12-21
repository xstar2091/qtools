#include "tags/viewmodel/taglistmodel.h"

#include <QString>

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

    const tags::domain::Tag &tag = m_tags.at(static_cast<std::size_t>(index.row()));
    switch (role) {
    case IdRole:
        return QVariant::fromValue<qint64>(tag.id);
    case NameRole:
    case Qt::DisplayRole:
        return QString::fromStdString(tag.name);
    case ColorRole:
        return QString::fromStdString(tag.color);
    default:
        return {};
    }
}

QHash<int, QByteArray> TagListModel::roleNames() const
{
    return {
        { IdRole, QByteArrayLiteral("tagId") },
        { NameRole, QByteArrayLiteral("name") },
        { ColorRole, QByteArrayLiteral("color") },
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
