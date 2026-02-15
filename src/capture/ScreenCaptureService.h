#pragma once

#include <QByteArray>
#include <QObject>
#include <QQueue>
#include <QSize>
#include <QString>
#include <QTimer>
#include <QVariantMap>

#include "platform/WindowDetector.h"

struct CaptureFrame {
    QByteArray pngData;
    QString base64;
    qint64 timestamp = 0;
    QVariantMap windowInfo;
    QSize screenSize;
};

class ScreenCaptureService : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    Q_PROPERTY(int intervalMs READ intervalMs WRITE setIntervalMs NOTIFY intervalChanged)
    Q_PROPERTY(QString currentSession READ currentSession NOTIFY sessionChanged)

public:
    explicit ScreenCaptureService(QObject *parent = nullptr);

    bool enabled() const;
    void setEnabled(bool value);

    int intervalMs() const;
    void setIntervalMs(int value);

    QString currentSession() const;

    Q_INVOKABLE QVariantMap getLatestFrame();
    Q_INVOKABLE void setBufferSize(int size);
    Q_INVOKABLE void captureNow();

signals:
    void enabledChanged();
    void intervalChanged();
    void sessionChanged();
    void frameCaptured(const QVariantMap &info);

private:
    QTimer m_captureTimer;
    QQueue<CaptureFrame> m_buffer;
    int m_bufferSize = 30;
    int m_intervalMs = 2000;
    bool m_enabled = true;
    QString m_currentSession;

    WindowDetector m_windowDetector;
};
