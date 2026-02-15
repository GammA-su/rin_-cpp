#pragma once

#include <QHash>
#include <QJsonObject>
#include <QObject>
#include <QProcess>
#include <QTimer>

class SidecarBridge : public QObject {
    Q_OBJECT
public:
    explicit SidecarBridge(QObject *parent = nullptr);

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE QString sendRequest(const QString &action, const QJsonObject &payload);
    Q_INVOKABLE QString sendQuery(const QString &text);

signals:
    void responseReceived(const QString &requestId, const QJsonObject &data);
    void streamChunk(const QString &requestId, const QString &chunk);
    void errorOccurred(const QString &requestId, const QString &error);
    void sidecarStarted();
    void sidecarStopped();
    void sidecarCrashed(int restartAttempt);

private slots:
    void onReadyReadStdout();
    void onReadyReadStderr();
    void onProcessFinished(int exitCode, QProcess::ExitStatus status);

private:
    struct PendingRequest {
        QTimer *timeoutTimer = nullptr;
    };

    void parseLine(const QByteArray &line);
    QString resolveSidecarPath() const;

    QProcess *m_process = nullptr;
    QHash<QString, PendingRequest> m_pendingRequests;
    QByteArray m_readBuffer;
    int m_restartCount = 0;
    static constexpr int MAX_RESTARTS = 3;
    bool m_stopping = false;
};
