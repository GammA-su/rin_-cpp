#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QObject>

class SettingsManager;

class LLMHttpClient : public QObject {
    Q_OBJECT
public:
    explicit LLMHttpClient(QObject *parent = nullptr);

    void setSettingsManager(SettingsManager *settings);

    Q_INVOKABLE void complete(const QJsonArray &messages, const QString &mode = QStringLiteral("cloud"));
    Q_INVOKABLE void completeWithImage(const QJsonArray &messages, const QString &imageBase64,
                                       const QString &mode = QStringLiteral("local"));

signals:
    void responseReady(const QString &text);
    void streamChunk(const QString &chunk);
    void streamFinished(const QString &fullText);
    void errorOccurred(const QString &error);

private:
    void postJson(const QUrl &url, const QJsonObject &payload, const QList<QPair<QByteArray, QByteArray>> &headers,
                  bool parseAsOllama = false);

    QNetworkAccessManager m_nam;
    SettingsManager *m_settings = nullptr;
};
