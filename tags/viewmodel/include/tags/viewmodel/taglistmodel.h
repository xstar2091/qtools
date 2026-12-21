#pragma once

#include <QAbstractListModel>
#include <QHash>

#include <vector>

#include "tags/domain/tag.h"
#include "tags/ports/itagrepository.h"

namespace tags::viewmodel {

// 把数据仓储适配成 QML 可直接绑定使用的列表模型
class TagListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Role {
        IdRole = Qt::UserRole + 1,
        NameRole,
        ColorRole,
    };
    Q_ENUM(Role)

    explicit TagListModel(tags::ports::ITagRepository &repository, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;

public slots:
    void reload();

signals:
    void countChanged();

private:
    tags::ports::ITagRepository &m_repository;
    std::vector<tags::domain::Tag> m_tags;
};

} // namespace tags::viewmodel
