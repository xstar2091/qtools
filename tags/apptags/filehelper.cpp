#include "filehelper.h"

#include <QFileInfo>

bool FileHelper::fileExists(const QUrl &url) const
{
    return QFileInfo::exists(url.toLocalFile());
}
