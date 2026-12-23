#pragma once

#include <QString>
#include <QtGlobal>

namespace tags::domain {

// 纯粹的图片数据：只有字段，没有行为
struct Image
{
    qint64 id = 0;
    qint64 albumId = 0;
    QString path;
    int position = 0;
};

} // namespace tags::domain
