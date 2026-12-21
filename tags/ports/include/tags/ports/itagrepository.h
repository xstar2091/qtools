#pragma once

#include <cstdint>
#include <vector>

#include "tags/domain/tag.h"

namespace tags::ports {

// 依赖倒置的仓储接口：上层只认这个抽象，具体实现由 adapters 提供
class ITagRepository
{
public:
    virtual ~ITagRepository();

    virtual std::vector<tags::domain::Tag> tags() = 0;
    virtual bool add(tags::domain::Tag &tag) = 0;
    virtual bool update(const tags::domain::Tag &tag) = 0;
    virtual bool remove(std::int64_t id) = 0;
};

} // namespace tags::ports
