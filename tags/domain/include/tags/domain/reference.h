#pragma once

#include <QtGlobal>

namespace tags::domain {

// 相册与标签的多对多关联：只有字段，没有行为
struct Reference
{
    qint64 albumId = 0;
    qint64 tagId = 0;
};

} // namespace tags::domain
