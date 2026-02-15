#include "capture/ScreenCaptureService.h"

#include <QBuffer>
#include <QDateTime>
#include <QGuiApplication>
#include <QImage>
#include <QPixmap>
#include <QScreen>

ScreenCaptureService::ScreenCaptureService(QObject *parent)
    : QObject(parent), m_windowDetector(this) {
    m_captureTimer.setInterval(m_intervalMs);
    connect(&m_captureTimer, &QTimer::timeout, this, &ScreenCaptureService::captureNow);

    if (m_enabled) {
        m_captureTimer.start();
    }
}

bool ScreenCaptureService::enabled() const {
    return m_enabled;
}

void ScreenCaptureService::setEnabled(bool value) {
    if (m_enabled == value) {
        return;
    }

    m_enabled = value;
    if (m_enabled) {
        m_captureTimer.start();
    } else {
        m_captureTimer.stop();
    }
    emit enabledChanged();
}

int ScreenCaptureService::intervalMs() const {
    return m_intervalMs;
}

void ScreenCaptureService::setIntervalMs(int value) {
    const int clamped = qMax(250, value);
    if (m_intervalMs == clamped) {
        return;
    }

    m_intervalMs = clamped;
    m_captureTimer.setInterval(m_intervalMs);
    emit intervalChanged();
}

QString ScreenCaptureService::currentSession() const {
    return m_currentSession;
}

void ScreenCaptureService::setBufferSize(int size) {
    m_bufferSize = qBound(1, size, 300);
    while (m_buffer.size() > m_bufferSize) {
        m_buffer.dequeue();
    }
}

void ScreenCaptureService::captureNow() {
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) {
        return;
    }

    const QPixmap shot = screen->grabWindow(0);
    if (shot.isNull()) {
        return;
    }

    QBuffer buffer;
    buffer.open(QIODevice::WriteOnly);
    shot.toImage().save(&buffer, "PNG");

    const WindowInfo window = m_windowDetector.getActiveWindow();

    CaptureFrame frame;
    frame.pngData = buffer.data();
    frame.timestamp = QDateTime::currentMSecsSinceEpoch();
    frame.windowInfo = window.toVariantMap();
    frame.screenSize = shot.size();

    m_buffer.enqueue(frame);
    while (m_buffer.size() > m_bufferSize) {
        m_buffer.dequeue();
    }

    const QString session = QStringLiteral("%1 - %2").arg(window.appName, window.title);
    if (session != m_currentSession) {
        m_currentSession = session;
        emit sessionChanged();
    }

    emit frameCaptured(window.toVariantMap());
}

QVariantMap ScreenCaptureService::getLatestFrame() {
    if (m_buffer.isEmpty()) {
        captureNow();
    }

    if (m_buffer.isEmpty()) {
        return {};
    }

    CaptureFrame &frame = m_buffer.back();
    if (frame.base64.isEmpty()) {
        frame.base64 = QString::fromLatin1(frame.pngData.toBase64());
    }

    return {
        {QStringLiteral("base64"), frame.base64},
        {QStringLiteral("timestamp"), frame.timestamp},
        {QStringLiteral("windowInfo"), frame.windowInfo},
        {QStringLiteral("width"), frame.screenSize.width()},
        {QStringLiteral("height"), frame.screenSize.height()},
    };
}
