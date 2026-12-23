#pragma once

#include <QString>
#include <QtGlobal>

namespace tags::domain {

// 纯粹的标签数据：只有字段，没有行为
struct Tag
{
    qint64 id = 0;
    QString name;
    int position = 0;
};

} // namespace tags::domain
