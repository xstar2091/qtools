#pragma once

#include <QString>
#include <QtGlobal>

namespace tags::domain {

// 纯粹的相册数据：只有字段，没有行为
struct Album
{
    qint64 id = 0;
    QString name;
    QString serial; // 数据库中可为空
    QString file;
    QString cover;
    int position = 0;
};

} // namespace tags::domain
