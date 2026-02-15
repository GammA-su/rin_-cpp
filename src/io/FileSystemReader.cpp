#include "io/FileSystemReader.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>

namespace {
constexpr qint64 MAX_READ_BYTES = 100 * 1024;
}

FileSystemReader::FileSystemReader(QObject *parent) : QObject(parent) {}

QString FileSystemReader::resolvePath(const QString &path) {
    QFileInfo fi(path);
    const QString canonical = fi.canonicalFilePath();
    if (!canonical.isEmpty()) {
        return canonical;
    }
    return QDir::cleanPath(fi.absoluteFilePath());
}

bool FileSystemReader::isDeniedPath(const QString &resolvedPath) {
    static const QStringList deniedPrefixes = {
        QStringLiteral("/proc"),
        QStringLiteral("/sys"),
        QStringLiteral("/dev"),
        QStringLiteral("/etc/shadow"),
        QStringLiteral("/etc/passwd"),
        QStringLiteral("C:/Windows/System32"),
        QStringLiteral("C:\\Windows\\System32"),
    };

    for (const QString &prefix : deniedPrefixes) {
        if (resolvedPath.startsWith(prefix, Qt::CaseInsensitive)) {
            return true;
        }
    }
    return false;
}

bool FileSystemReader::isLikelyBinary(const QByteArray &data) {
    const int scan = qMin<int>(data.size(), 512);
    for (int i = 0; i < scan; ++i) {
        if (data.at(i) == '\0') {
            return true;
        }
    }
    return false;
}

bool FileSystemReader::fileExists(const QString &path) {
    const QString resolved = resolvePath(path);
    if (isDeniedPath(resolved)) {
        return false;
    }

    QFileInfo fi(resolved);
    return fi.exists() && fi.isFile();
}

QVariantMap FileSystemReader::readFile(const QString &path) {
    const QString resolved = resolvePath(path);
    if (resolved.isEmpty()) {
        return {{QStringLiteral("success"), false},
                {QStringLiteral("error"), QStringLiteral("Path could not be resolved")}};
    }

    if (isDeniedPath(resolved)) {
        return {{QStringLiteral("success"), false},
                {QStringLiteral("error"), QStringLiteral("Access denied for this path")}};
    }

    QFile file(resolved);
    if (!file.open(QIODevice::ReadOnly)) {
        return {{QStringLiteral("success"), false},
                {QStringLiteral("error"), file.errorString()}};
    }

    QByteArray data = file.read(MAX_READ_BYTES + 1);
    if (isLikelyBinary(data)) {
        return {{QStringLiteral("success"), false},
                {QStringLiteral("error"), QStringLiteral("Binary file is not supported")}};
    }

    bool truncated = false;
    if (data.size() > MAX_READ_BYTES) {
        data = data.left(MAX_READ_BYTES);
        truncated = true;
    }

    QString content = QString::fromUtf8(data);
    if (truncated) {
        content.append(QStringLiteral("\n[TRUNCATED: file exceeded 100KB read limit]"));
    }

    return {{QStringLiteral("success"), true},
            {QStringLiteral("content"), content},
            {QStringLiteral("path"), resolved},
            {QStringLiteral("truncated"), truncated}};
}

QVariantMap FileSystemReader::readFileLines(const QString &path, int startLine, int endLine) {
    if (startLine < 1 || endLine < startLine) {
        return {{QStringLiteral("success"), false},
                {QStringLiteral("error"), QStringLiteral("Invalid line range")}};
    }

    const QVariantMap fileMap = readFile(path);
    if (!fileMap.value(QStringLiteral("success")).toBool()) {
        return fileMap;
    }

    const QString content = fileMap.value(QStringLiteral("content")).toString();
    const QStringList lines = content.split('\n');

    QStringList selected;
    for (int i = startLine; i <= endLine && i <= lines.size(); ++i) {
        selected.append(lines.at(i - 1));
    }

    return {{QStringLiteral("success"), true},
            {QStringLiteral("content"), selected.join('\n')},
            {QStringLiteral("startLine"), startLine},
            {QStringLiteral("endLine"), qMin(endLine, lines.size())}};
}
