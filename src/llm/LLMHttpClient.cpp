#include "llm/LLMHttpClient.h"

#include "settings/SettingsManager.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>

LLMHttpClient::LLMHttpClient(QObject *parent) : QObject(parent) {}

void LLMHttpClient::setSettingsManager(SettingsManager *settings) {
    m_settings = settings;
}

void LLMHttpClient::postJson(const QUrl &url, const QJsonObject &payload,
                             const QList<QPair<QByteArray, QByteArray>> &headers, bool parseAsOllama) {
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    for (const auto &header : headers) {
        req.setRawHeader(header.first, header.second);
    }

    QNetworkReply *reply = m_nam.post(req, QJsonDocument(payload).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply, parseAsOllama]() {
        const auto cleanup = qScopeGuard([reply]() { reply->deleteLater(); });

        if (reply->error() != QNetworkReply::NoError) {
            emit errorOccurred(reply->errorString());
            return;
        }

        const QByteArray body = reply->readAll();
        const QJsonDocument doc = QJsonDocument::fromJson(body);
        if (!doc.isObject()) {
            emit errorOccurred(QStringLiteral("Invalid JSON response from model endpoint"));
            return;
        }

        const QJsonObject obj = doc.object();
        QString text;

        if (parseAsOllama) {
            text = obj.value(QStringLiteral("message")).toObject().value(QStringLiteral("content")).toString();
            if (text.isEmpty()) {
                text = obj.value(QStringLiteral("response")).toString();
            }
        } else {
            const QJsonArray choices = obj.value(QStringLiteral("choices")).toArray();
            if (!choices.isEmpty()) {
                text = choices.first().toObject().value(QStringLiteral("message")).toObject().value(QStringLiteral("content")).toString();
            }
        }

        if (text.isEmpty()) {
            text = QStringLiteral("(No text returned by model)");
        }

        emit responseReady(text);
        emit streamFinished(text);
    });
}

void LLMHttpClient::complete(const QJsonArray &messages, const QString &mode) {
    const bool useLocal = (mode == QStringLiteral("local"));

    if (useLocal) {
        const QString endpoint = m_settings ? m_settings->localEndpoint() : QStringLiteral("http://127.0.0.1:11434/api/chat");
        const QString model = m_settings ? m_settings->localModel() : QStringLiteral("llama3.1");

        QJsonObject payload;
        payload.insert(QStringLiteral("model"), model);
        payload.insert(QStringLiteral("messages"), messages);
        payload.insert(QStringLiteral("stream"), false);

        postJson(QUrl(endpoint), payload, {}, true);
        return;
    }

    const QString endpoint = m_settings ? m_settings->cloudEndpoint()
                                        : QStringLiteral("https://api.openai.com/v1/chat/completions");
    const QString model = m_settings ? m_settings->cloudModel() : QStringLiteral("gpt-4o-mini");
    const QString apiKey = m_settings ? m_settings->cloudApiKey() : QString();

    QJsonObject payload;
    payload.insert(QStringLiteral("model"), model);
    payload.insert(QStringLiteral("messages"), messages);

    QList<QPair<QByteArray, QByteArray>> headers;
    if (!apiKey.isEmpty()) {
        headers.append({QByteArray("Authorization"), QByteArray("Bearer ") + apiKey.toUtf8()});
    }

    postJson(QUrl(endpoint), payload, headers, false);
}

void LLMHttpClient::completeWithImage(const QJsonArray &messages, const QString &imageBase64, const QString &mode) {
    QJsonArray adapted = messages;
    if (!adapted.isEmpty()) {
        QJsonObject last = adapted.last().toObject();

        QJsonArray content;
        QJsonObject textPart;
        textPart.insert(QStringLiteral("type"), QStringLiteral("text"));
        textPart.insert(QStringLiteral("text"), last.value(QStringLiteral("content")).toString());

        QJsonObject imagePart;
        imagePart.insert(QStringLiteral("type"), QStringLiteral("image_url"));
        imagePart.insert(QStringLiteral("image_url"),
                         QJsonObject{{QStringLiteral("url"), QStringLiteral("data:image/png;base64,") + imageBase64}});

        content.append(textPart);
        content.append(imagePart);

        last.insert(QStringLiteral("content"), content);
        adapted.replace(adapted.size() - 1, last);
    }

    complete(adapted, mode);
}
