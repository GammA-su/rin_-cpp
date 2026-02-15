#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QObject>
#include <QVariantList>

class ScreenCaptureService;
class WindowDetector;
class HotkeyManager;
class ClipboardMonitor;
class FileSystemReader;
class SidecarBridge;
class LLMHttpClient;
class SettingsManager;
class HealthReminderService;

class AppController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString currentAnswer READ currentAnswer NOTIFY currentAnswerChanged)
    Q_PROPERTY(QString currentSession READ currentSession NOTIFY currentSessionChanged)
    Q_PROPERTY(bool inputBarOpen READ inputBarOpen WRITE setInputBarOpen NOTIFY inputBarOpenChanged)
    Q_PROPERTY(bool settingsOpen READ settingsOpen WRITE setSettingsOpen NOTIFY settingsOpenChanged)
    Q_PROPERTY(QVariantList annotations READ annotations NOTIFY annotationsChanged)
    Q_PROPERTY(bool tutorialActive READ tutorialActive NOTIFY tutorialStateChanged)
    Q_PROPERTY(int tutorialCurrentStep READ tutorialCurrentStep NOTIFY tutorialStateChanged)
    Q_PROPERTY(QVariantList tutorialSteps READ tutorialSteps NOTIFY tutorialStateChanged)

public:
    explicit AppController(SettingsManager *settings, QObject *parent = nullptr);

    QString currentAnswer() const;
    QString currentSession() const;
    bool inputBarOpen() const;
    void setInputBarOpen(bool value);

    bool settingsOpen() const;
    void setSettingsOpen(bool value);

    QVariantList annotations() const;
    bool tutorialActive() const;
    int tutorialCurrentStep() const;
    QVariantList tutorialSteps() const;

    Q_INVOKABLE void start();
    Q_INVOKABLE void submitQuery(const QString &text);
    Q_INVOKABLE void openInputBar();
    Q_INVOKABLE void dismissAnswer();

    Q_INVOKABLE void tutorialNext();
    Q_INVOKABLE void tutorialPrev();
    Q_INVOKABLE void tutorialClose();

signals:
    void currentAnswerChanged();
    void currentSessionChanged();
    void inputBarOpenChanged();
    void settingsOpenChanged();
    void annotationsChanged();
    void tutorialStateChanged();

    void answerReceived(const QString &answer);
    void answerStreamChunk(const QString &chunk);
    void annotationsReceived(const QJsonArray &annotations);
    void tutorialStepsReceived(const QJsonArray &steps);
    void clipboardExplanation(const QString &explanation);
    void reminderTriggered(const QString &message);
    void errorOccurred(const QString &error);

private slots:
    void onClipboardChanged(const QString &text);
    void onSidecarResponse(const QString &requestId, const QJsonObject &data);
    void onSidecarStream(const QString &requestId, const QString &chunk);

private:
    bool queryNeedsVision(const QString &text) const;
    void setCurrentAnswer(const QString &text);

    ScreenCaptureService *m_capture = nullptr;
    WindowDetector *m_windowDetector = nullptr;
    HotkeyManager *m_hotkeyManager = nullptr;
    ClipboardMonitor *m_clipboardMonitor = nullptr;
    FileSystemReader *m_fileSystemReader = nullptr;
    SidecarBridge *m_sidecar = nullptr;
    LLMHttpClient *m_llmClient = nullptr;
    SettingsManager *m_settings = nullptr;
    HealthReminderService *m_healthService = nullptr;

    QString m_currentAnswer;
    QString m_currentSession;
    bool m_inputBarOpen = false;
    bool m_settingsOpen = false;

    QVariantList m_annotations;
    QVariantList m_tutorialSteps;
    int m_tutorialCurrentStep = 0;

    QString m_inflightSidecarRequest;
};
