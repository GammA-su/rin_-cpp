#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>

struct WindowInfo {
    QString title;
    QString appName;
    quint32 processId = 0;
    QString detectedMode = QStringLiteral("general");

    QVariantMap toVariantMap() const;
    static WindowInfo fromVariantMap(const QVariantMap &map);
};

Q_DECLARE_METATYPE(WindowInfo)

class WindowDetector : public QObject {
    Q_OBJECT
public:
    explicit WindowDetector(QObject *parent = nullptr);

    Q_INVOKABLE WindowInfo getActiveWindow();
    Q_INVOKABLE QVariantMap getActiveWindowMap();

    static QString detectMode(const QString &appNameOrTitle);
};
