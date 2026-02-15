#include "AppController.h"

#include "capture/ScreenCaptureService.h"
#include "input/ClipboardMonitor.h"
#include "input/HotkeyManager.h"
#include "io/FileSystemReader.h"
#include "llm/LLMHttpClient.h"
#include "platform/WindowDetector.h"
#include "services/HealthReminderService.h"
#include "settings/SettingsManager.h"
#include "sidecar/SidecarBridge.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>

AppController::AppController(SettingsManager *settings, QObject *parent)
    : QObject(parent),
      m_capture(new ScreenCaptureService(this)),
      m_windowDetector(new WindowDetector(this)),
      m_hotkeyManager(new HotkeyManager(this)),
      m_clipboardMonitor(new ClipboardMonitor(this)),
      m_fileSystemReader(new FileSystemReader(this)),
      m_sidecar(new SidecarBridge(this)),
      m_llmClient(new LLMHttpClient(this)),
      m_settings(settings),
      m_healthService(new HealthReminderService(this)) {
    m_llmClient->setSettingsManager(m_settings);

    connect(m_capture, &ScreenCaptureService::sessionChanged, this, [this]() {
        const QString latest = m_capture->currentSession();
        if (latest != m_currentSession) {
            m_currentSession = latest;
            emit currentSessionChanged();
        }
    });

    connect(m_hotkeyManager, &HotkeyManager::hotkeyTriggered, this, [this](const QString &action) {
        if (action == QStringLiteral("ask")) {
            openInputBar();
        }
    });

    connect(m_clipboardMonitor, &ClipboardMonitor::clipboardChanged, this, &AppController::onClipboardChanged);

    connect(m_sidecar, &SidecarBridge::streamChunk, this, &AppController::onSidecarStream);
    connect(m_sidecar, &SidecarBridge::responseReceived, this, &AppController::onSidecarResponse);
    connect(m_sidecar, &SidecarBridge::errorOccurred, this,
            [this](const QString &, const QString &error) { emit errorOccurred(error); });

    connect(m_llmClient, &LLMHttpClient::responseReady, this,
            [this](const QString &text) {
                setCurrentAnswer(text);
                emit answerReceived(text);
            });

    connect(m_llmClient, &LLMHttpClient::streamChunk, this,
            [this](const QString &chunk) {
                m_currentAnswer += chunk;
                emit currentAnswerChanged();
                emit answerStreamChunk(chunk);
            });

    connect(m_llmClient, &LLMHttpClient::errorOccurred, this, [this](const QString &error) { emit errorOccurred(error); });

    connect(m_healthService, &HealthReminderService::reminderTriggered, this, &AppController::reminderTriggered);

    m_clipboardMonitor->setEnabled(m_settings->clipboardWatcher());
    m_capture->setIntervalMs(m_settings->screenshotIntervalSec() * 1000);
    m_capture->setBufferSize(m_settings->screenshotBufferSize());
}

QString AppController::currentAnswer() const {
    return m_currentAnswer;
}

QString AppController::currentSession() const {
    return m_currentSession;
}

bool AppController::inputBarOpen() const {
    return m_inputBarOpen;
}

void AppController::setInputBarOpen(bool value) {
    if (m_inputBarOpen == value) {
        return;
    }
    m_inputBarOpen = value;
    emit inputBarOpenChanged();
}

bool AppController::settingsOpen() const {
    return m_settingsOpen;
}

void AppController::setSettingsOpen(bool value) {
    if (m_settingsOpen == value) {
        return;
    }
    m_settingsOpen = value;
    emit settingsOpenChanged();
}

QVariantList AppController::annotations() const {
    return m_annotations;
}

bool AppController::tutorialActive() const {
    return !m_tutorialSteps.isEmpty();
}

int AppController::tutorialCurrentStep() const {
    return m_tutorialCurrentStep;
}

QVariantList AppController::tutorialSteps() const {
    return m_tutorialSteps;
}

void AppController::setCurrentAnswer(const QString &text) {
    if (m_currentAnswer == text) {
        return;
    }
    m_currentAnswer = text;
    emit currentAnswerChanged();
}

void AppController::start() {
    m_capture->captureNow();
    m_sidecar->start();

    if (m_settings->healthReminders()) {
        m_healthService->start(m_settings->healthIntervalMin());
    }

    m_hotkeyManager->registerHotkey(QStringLiteral("ask"), m_settings->hotkeyAsk());
}

bool AppController::queryNeedsVision(const QString &text) const {
    const QString lower = text.toLower();
    static const QStringList visualHints = {
        QStringLiteral("screen"), QStringLiteral("here"), QStringLiteral("this"),
        QStringLiteral("show me"), QStringLiteral("where"), QStringLiteral("click"),
        QStringLiteral("on my desktop"), QStringLiteral("what is this"),
    };

    for (const QString &hint : visualHints) {
        if (lower.contains(hint)) {
            return true;
        }
    }

    const QString mode = m_windowDetector->getActiveWindow().detectedMode;
    return mode == QStringLiteral("coding") || mode == QStringLiteral("gaming");
}

void AppController::submitQuery(const QString &text) {
    if (text.trimmed().isEmpty()) {
        return;
    }

    setInputBarOpen(false);
    setCurrentAnswer(QString());

    if (queryNeedsVision(text)) {
        const QVariantMap frame = m_capture->getLatestFrame();

        QJsonObject payload;
        payload.insert(QStringLiteral("text"), text);
        payload.insert(QStringLiteral("screenshotBase64"), frame.value(QStringLiteral("base64")).toString());
        payload.insert(QStringLiteral("windowInfo"), QJsonObject::fromVariantMap(frame.value(QStringLiteral("windowInfo")).toMap()));

        m_inflightSidecarRequest = m_sidecar->sendRequest(QStringLiteral("query"), payload);
        return;
    }

    QJsonArray messages;
    messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("system")},
                                {QStringLiteral("content"), QStringLiteral("You are KAORI, a concise desktop companion.")}});
    messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")}, {QStringLiteral("content"), text}});

    m_llmClient->complete(messages, QStringLiteral("cloud"));
}

void AppController::openInputBar() {
    setInputBarOpen(true);
}

void AppController::dismissAnswer() {
    setCurrentAnswer(QString());
}

void AppController::tutorialNext() {
    if (m_tutorialSteps.isEmpty()) {
        return;
    }

    m_tutorialCurrentStep = qMin(m_tutorialCurrentStep + 1, m_tutorialSteps.size() - 1);
    emit tutorialStateChanged();

    const QVariantMap step = m_tutorialSteps.at(m_tutorialCurrentStep).toMap();
    m_annotations = step.value(QStringLiteral("annotations")).toList();
    emit annotationsChanged();
}

void AppController::tutorialPrev() {
    if (m_tutorialSteps.isEmpty()) {
        return;
    }

    m_tutorialCurrentStep = qMax(0, m_tutorialCurrentStep - 1);
    emit tutorialStateChanged();

    const QVariantMap step = m_tutorialSteps.at(m_tutorialCurrentStep).toMap();
    m_annotations = step.value(QStringLiteral("annotations")).toList();
    emit annotationsChanged();
}

void AppController::tutorialClose() {
    m_tutorialSteps.clear();
    m_tutorialCurrentStep = 0;
    m_annotations.clear();
    emit tutorialStateChanged();
    emit annotationsChanged();
}

void AppController::onClipboardChanged(const QString &text) {
    QJsonArray messages;
    messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("system")},
                                {QStringLiteral("content"), QStringLiteral("Explain this clipboard text briefly.")}});
    messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")}, {QStringLiteral("content"), text}});

    connect(m_llmClient, &LLMHttpClient::responseReady, this,
            [this](const QString &response) { emit clipboardExplanation(response); }, Qt::SingleShotConnection);

    m_llmClient->complete(messages, QStringLiteral("cloud"));
}

void AppController::onSidecarStream(const QString &requestId, const QString &chunk) {
    if (requestId != m_inflightSidecarRequest) {
        return;
    }

    m_currentAnswer += chunk;
    emit currentAnswerChanged();
    emit answerStreamChunk(chunk);
}

void AppController::onSidecarResponse(const QString &requestId, const QJsonObject &data) {
    if (requestId != m_inflightSidecarRequest) {
        return;
    }

    const QString answer = data.value(QStringLiteral("answer")).toString();
    if (!answer.isEmpty()) {
        setCurrentAnswer(answer);
        emit answerReceived(answer);
    }

    const QJsonArray annotations = data.value(QStringLiteral("annotations")).toArray();
    if (!annotations.isEmpty()) {
        m_annotations = annotations.toVariantList();
        emit annotationsChanged();
        emit annotationsReceived(annotations);
    }

    const QJsonArray steps = data.value(QStringLiteral("tutorial_steps")).toArray();
    if (!steps.isEmpty()) {
        m_tutorialSteps = steps.toVariantList();
        m_tutorialCurrentStep = 0;
        emit tutorialStateChanged();
        emit tutorialStepsReceived(steps);

        const QVariantMap step0 = m_tutorialSteps.first().toMap();
        m_annotations = step0.value(QStringLiteral("annotations")).toList();
        emit annotationsChanged();
    }
}
