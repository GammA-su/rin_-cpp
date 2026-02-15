#pragma once

#include <QObject>
#include <QVariantMap>

class FileSystemReader : public QObject {
    Q_OBJECT
public:
    explicit FileSystemReader(QObject *parent = nullptr);

    Q_INVOKABLE QVariantMap readFile(const QString &path);
    Q_INVOKABLE bool fileExists(const QString &path);
    Q_INVOKABLE QVariantMap readFileLines(const QString &path, int startLine, int endLine);

private:
    static bool isDeniedPath(const QString &resolvedPath);
    static bool isLikelyBinary(const QByteArray &data);
    static QString resolvePath(const QString &path);
};
