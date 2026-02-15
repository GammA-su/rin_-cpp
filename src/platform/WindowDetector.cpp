#include "WindowDetector.h"

#include <QStringList>

WindowDetector::WindowDetector(QObject *parent) : QObject(parent) {}

QVariantMap WindowInfo::toVariantMap() const {
    return {
        {QStringLiteral("title"), title},
        {QStringLiteral("appName"), appName},
        {QStringLiteral("processId"), processId},
        {QStringLiteral("detectedMode"), detectedMode},
    };
}

WindowInfo WindowInfo::fromVariantMap(const QVariantMap &map) {
    WindowInfo info;
    info.title = map.value(QStringLiteral("title")).toString();
    info.appName = map.value(QStringLiteral("appName")).toString();
    info.processId = map.value(QStringLiteral("processId")).toUInt();
    info.detectedMode = map.value(QStringLiteral("detectedMode"), QStringLiteral("general")).toString();
    return info;
}

QVariantMap WindowDetector::getActiveWindowMap() {
    return getActiveWindow().toVariantMap();
}

QString WindowDetector::detectMode(const QString &appNameOrTitle) {
    const QString text = appNameOrTitle.toLower();

    static const QStringList coding = {
        QStringLiteral("code"),       QStringLiteral("vscodium"), QStringLiteral("nvim"),
        QStringLiteral("vim"),        QStringLiteral("idea"),     QStringLiteral("pycharm"),
        QStringLiteral("clion"),      QStringLiteral("rider"),    QStringLiteral("goland"),
        QStringLiteral("sublime"),    QStringLiteral("emacs"),    QStringLiteral("qt creator"),
        QStringLiteral("zed"),        QStringLiteral("cursor"),
    };

    static const QStringList gaming = {
        QStringLiteral("steam"),      QStringLiteral("lutris"),   QStringLiteral("heroic"),
        QStringLiteral("battle.net"), QStringLiteral("epic"),     QStringLiteral("game"),
        QStringLiteral("dota"),       QStringLiteral("valorant"), QStringLiteral("league of legends"),
    };

    static const QStringList work = {
        QStringLiteral("chrome"),     QStringLiteral("firefox"),  QStringLiteral("edge"),
        QStringLiteral("outlook"),    QStringLiteral("thunderbird"),
        QStringLiteral("word"),       QStringLiteral("excel"),    QStringLiteral("powerpoint"),
        QStringLiteral("libreoffice"), QStringLiteral("slack"),   QStringLiteral("teams"),
        QStringLiteral("notion"),
    };

    for (const QString &token : coding) {
        if (text.contains(token)) {
            return QStringLiteral("coding");
        }
    }

    for (const QString &token : gaming) {
        if (text.contains(token)) {
            return QStringLiteral("gaming");
        }
    }

    for (const QString &token : work) {
        if (text.contains(token)) {
            return QStringLiteral("work");
        }
    }

    return QStringLiteral("general");
}
