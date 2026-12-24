#pragma once

#include <QList>
#include <QtGlobal>

#include "tags/domain/album.h"

namespace tags::ports {

// 依赖倒置的相册仓储接口：上层只认这个抽象，具体实现由 adapters 提供
class IAlbumRepository
{
public:
    virtual ~IAlbumRepository();

    virtual QList<tags::domain::Album> albums() = 0;
};

} // namespace tags::ports
