#pragma once

#include <QSqlDatabase>
#include <QString>

#include "tags/ports/itagrepository.h"

namespace tags::sqlite {

class SqliteTagRepository final : public tags::ports::ITagRepository
{
public:
    explicit SqliteTagRepository(const QString &databasePath);
    ~SqliteTagRepository() override;

    std::vector<tags::domain::Tag> tags() override;
    bool add(tags::domain::Tag &tag) override;
    bool update(const tags::domain::Tag &tag) override;
    bool remove(std::int64_t id) override;

    bool isOpen() const;

private:
    bool createSchema();

    QSqlDatabase m_db;
};

} // namespace tags::sqlite
