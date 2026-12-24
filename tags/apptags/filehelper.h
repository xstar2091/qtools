#pragma once

#include <QObject>
#include <QUrl>

// QML 没有判断文件是否存在的接口，这里补一个最小的文件工具
class FileHelper : public QObject
{
    Q_OBJECT

public:
    explicit FileHelper(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE bool fileExists(const QUrl &url) const;
};
