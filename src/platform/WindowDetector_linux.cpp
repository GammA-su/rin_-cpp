#include "WindowDetector.h"

#include <QFile>
#include <QProcess>
#include <QRegularExpression>

namespace {
QString runCommand(const QString &command) {
    QProcess proc;
    proc.start(QStringLiteral("bash"), {QStringLiteral("-lc"), command});
    if (!proc.waitForFinished(500)) {
        return {};
    }
    return QString::fromUtf8(proc.readAllStandardOutput()).trimmed();
}
} // namespace

WindowInfo WindowDetector::getActiveWindow() {
    WindowInfo info;

    if (!qEnvironmentVariableIsEmpty("WAYLAND_DISPLAY")) {
        info.title = QStringLiteral("Unknown Window (Wayland)");
        info.appName = QStringLiteral("Unknown App");
        info.detectedMode = QStringLiteral("general");
        return info;
    }

    const QString active = runCommand(QStringLiteral("xprop -root _NET_ACTIVE_WINDOW 2>/dev/null"));
    QRegularExpression rxId(QStringLiteral("0x[0-9a-fA-F]+"));
    const QRegularExpressionMatch idMatch = rxId.match(active);

    if (!idMatch.hasMatch()) {
        info.title = QStringLiteral("Unknown Window");
        info.appName = QStringLiteral("Unknown App");
        info.detectedMode = QStringLiteral("general");
        return info;
    }

    const QString windowId = idMatch.captured(0);
    const QString details = runCommand(
        QStringLiteral("xprop -id %1 _NET_WM_NAME WM_NAME _NET_WM_PID 2>/dev/null").arg(windowId));

    QRegularExpression rxTitle(QStringLiteral(R"((?:_NET_WM_NAME\(UTF8_STRING\)|WM_NAME\(STRING\)) = \"(.*)\")"));
    QRegularExpression rxPid(QStringLiteral(R"(_NET_WM_PID\(CARDINAL\) = ([0-9]+))"));

    const auto titleMatch = rxTitle.match(details);
    const auto pidMatch = rxPid.match(details);

    if (titleMatch.hasMatch()) {
        info.title = titleMatch.captured(1);
    }

    if (pidMatch.hasMatch()) {
        info.processId = pidMatch.captured(1).toUInt();
    }

    if (info.processId != 0) {
        QFile commFile(QStringLiteral("/proc/%1/comm").arg(info.processId));
        if (commFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            info.appName = QString::fromUtf8(commFile.readAll()).trimmed();
        }
    }

    if (info.title.isEmpty()) {
        info.title = QStringLiteral("Unknown Window");
    }
    if (info.appName.isEmpty()) {
        info.appName = QStringLiteral("Unknown App");
    }

    info.detectedMode = detectMode(info.appName + QStringLiteral(" ") + info.title);
    return info;
}
