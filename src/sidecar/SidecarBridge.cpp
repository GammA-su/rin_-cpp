#include "sidecar/SidecarBridge.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QUuid>

Q_LOGGING_CATEGORY(kaoriSidecar, "kaori.sidecar")

SidecarBridge::SidecarBridge(QObject *parent) : QObject(parent), m_process(new QProcess(this)) {
    connect(m_process, &QProcess::readyReadStandardOutput, this, &SidecarBridge::onReadyReadStdout);
    connect(m_process, &QProcess::readyReadStandardError, this, &SidecarBridge::onReadyReadStderr);
    connect(m_process, &QProcess::finished, this, &SidecarBridge::onProcessFinished);
}

QString SidecarBridge::resolveSidecarPath() const {
    const QString inCwd = QDir::current().filePath(QStringLiteral("ai-core/main.py"));
    if (QFileInfo::exists(inCwd)) {
        return inCwd;
    }

    const QString inShare =
        QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("../share/kaori/ai-core/main.py"));
    return inShare;
}

void SidecarBridge::start() {
    if (m_process->state() != QProcess::NotRunning) {
        return;
    }

    if (m_restartCount > MAX_RESTARTS) {
        emit errorOccurred(QString(), QStringLiteral("Sidecar restart limit reached"));
        return;
    }

    const QString program = qEnvironmentVariableIsSet("KAORI_PYTHON")
                                ? QString::fromUtf8(qgetenv("KAORI_PYTHON"))
                                : QStringLiteral("python3");

    const QString path = resolveSidecarPath();
    if (!QFileInfo::exists(path)) {
        emit errorOccurred(QString(), QStringLiteral("Sidecar file not found: %1").arg(path));
        return;
    }

    m_process->start(program, {path});
    if (!m_process->waitForStarted(1000)) {
        emit errorOccurred(QString(), QStringLiteral("Failed to start sidecar process"));
        return;
    }

    m_stopping = false;
    emit sidecarStarted();
}

void SidecarBridge::stop() {
    if (m_process->state() == QProcess::NotRunning) {
        return;
    }

    m_stopping = true;
    m_process->write("quit\n");
    if (!m_process->waitForFinished(1000)) {
        m_process->kill();
        m_process->waitForFinished(500);
    }
}

QString SidecarBridge::sendRequest(const QString &action, const QJsonObject &payload) {
    if (m_process->state() == QProcess::NotRunning) {
        start();
    }

    if (m_process->state() == QProcess::NotRunning) {
        emit errorOccurred(QString(), QStringLiteral("Sidecar is not running"));
        return {};
    }

    const QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);

    QJsonObject request;
    request.insert(QStringLiteral("id"), id);
    request.insert(QStringLiteral("action"), action);
    request.insert(QStringLiteral("payload"), payload);

    PendingRequest pending;
    pending.timeoutTimer = new QTimer(this);
    pending.timeoutTimer->setSingleShot(true);
    connect(pending.timeoutTimer, &QTimer::timeout, this, [this, id]() {
        if (!m_pendingRequests.contains(id)) {
            return;
        }
        emit errorOccurred(id, QStringLiteral("Sidecar request timed out"));

        PendingRequest pending = m_pendingRequests.take(id);
        if (pending.timeoutTimer) {
            pending.timeoutTimer->deleteLater();
        }
    });
    pending.timeoutTimer->start(30000);
    m_pendingRequests.insert(id, pending);

    const QByteArray line = QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n';
    m_process->write(line);

    return id;
}

QString SidecarBridge::sendQuery(const QString &text) {
    QJsonObject payload;
    payload.insert(QStringLiteral("text"), text);
    return sendRequest(QStringLiteral("query"), payload);
}

void SidecarBridge::onReadyReadStdout() {
    m_readBuffer.append(m_process->readAllStandardOutput());

    int newlineIndex = -1;
    while ((newlineIndex = m_readBuffer.indexOf('\n')) >= 0) {
        const QByteArray line = m_readBuffer.left(newlineIndex).trimmed();
        m_readBuffer.remove(0, newlineIndex + 1);

        if (!line.isEmpty()) {
            parseLine(line);
        }
    }
}

void SidecarBridge::onReadyReadStderr() {
    const QByteArray data = m_process->readAllStandardError();
    if (!data.isEmpty()) {
        qCWarning(kaoriSidecar) << data;
    }
}

void SidecarBridge::parseLine(const QByteArray &line) {
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(line, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        emit errorOccurred(QString(), QStringLiteral("Invalid sidecar response line"));
        return;
    }

    const QJsonObject obj = doc.object();
    const QString id = obj.value(QStringLiteral("id")).toString();
    const QString status = obj.value(QStringLiteral("status")).toString();
    const QJsonObject data = obj.value(QStringLiteral("data")).toObject();

    // Any valid response indicates the sidecar is healthy again.
    m_restartCount = 0;

    if (status == QStringLiteral("streaming")) {
        emit streamChunk(id, data.value(QStringLiteral("chunk")).toString());
        return;
    }

    if (status == QStringLiteral("error")) {
        emit errorOccurred(id, data.value(QStringLiteral("error")).toString());
    } else {
        emit responseReceived(id, data);
    }

    if (m_pendingRequests.contains(id)) {
        PendingRequest pending = m_pendingRequests.take(id);
        if (pending.timeoutTimer) {
            pending.timeoutTimer->stop();
            pending.timeoutTimer->deleteLater();
        }
    }
}

void SidecarBridge::onProcessFinished(int, QProcess::ExitStatus) {
    emit sidecarStopped();

    if (m_stopping) {
        m_stopping = false;
        m_restartCount = 0;
        return;
    }

    ++m_restartCount;
    if (m_restartCount <= MAX_RESTARTS) {
        emit sidecarCrashed(m_restartCount);
        start();
    }
}
