#pragma once

#include <QObject>
#include <QSettings>
#include <QString>

class SettingsManager : public QObject {
    Q_OBJECT

#define SETTING_PROPERTY(type, name) \
    Q_PROPERTY(type name READ name WRITE set##name NOTIFY settingsChanged)

    SETTING_PROPERTY(int, characterX)
    SETTING_PROPERTY(int, characterY)
    SETTING_PROPERTY(QString, language)
    SETTING_PROPERTY(bool, startupWithOS)

    SETTING_PROPERTY(QString, cloudProvider)
    SETTING_PROPERTY(QString, cloudApiKey)
    SETTING_PROPERTY(QString, cloudModel)
    SETTING_PROPERTY(QString, cloudEndpoint)
    SETTING_PROPERTY(QString, localProvider)
    SETTING_PROPERTY(QString, localModel)
    SETTING_PROPERTY(QString, localEndpoint)
    SETTING_PROPERTY(QString, localVisionModel)

    SETTING_PROPERTY(bool, ocrEnabled)
    SETTING_PROPERTY(int, screenshotIntervalSec)
    SETTING_PROPERTY(int, screenshotBufferSize)

    SETTING_PROPERTY(bool, codingMode)
    SETTING_PROPERTY(bool, gamingMode)
    SETTING_PROPERTY(bool, workMode)
    SETTING_PROPERTY(bool, translationOverlay)
    SETTING_PROPERTY(bool, clipboardWatcher)
    SETTING_PROPERTY(bool, clipboardSensitiveGuard)
    SETTING_PROPERTY(bool, healthReminders)
    SETTING_PROPERTY(int, healthIntervalMin)
    SETTING_PROPERTY(QString, musicService)
    SETTING_PROPERTY(bool, memoryEnabled)

    SETTING_PROPERTY(bool, proactiveHelp)
    SETTING_PROPERTY(bool, idleDetection)
    SETTING_PROPERTY(int, idleThresholdSec)
    SETTING_PROPERTY(bool, contextSuggestions)

    SETTING_PROPERTY(QString, hotkeyAsk)
    SETTING_PROPERTY(QString, hotkeyToggleOverlay)
    SETTING_PROPERTY(QString, hotkeyToggleClipboard)

#undef SETTING_PROPERTY

public:
    explicit SettingsManager(QObject *parent = nullptr);

#define DECLARE_SETTING(type, name) \
    type name() const;                \
    void set##name(const type &value);

    DECLARE_SETTING(int, characterX)
    DECLARE_SETTING(int, characterY)
    DECLARE_SETTING(QString, language)
    DECLARE_SETTING(bool, startupWithOS)

    DECLARE_SETTING(QString, cloudProvider)
    DECLARE_SETTING(QString, cloudApiKey)
    DECLARE_SETTING(QString, cloudModel)
    DECLARE_SETTING(QString, cloudEndpoint)
    DECLARE_SETTING(QString, localProvider)
    DECLARE_SETTING(QString, localModel)
    DECLARE_SETTING(QString, localEndpoint)
    DECLARE_SETTING(QString, localVisionModel)

    DECLARE_SETTING(bool, ocrEnabled)
    DECLARE_SETTING(int, screenshotIntervalSec)
    DECLARE_SETTING(int, screenshotBufferSize)

    DECLARE_SETTING(bool, codingMode)
    DECLARE_SETTING(bool, gamingMode)
    DECLARE_SETTING(bool, workMode)
    DECLARE_SETTING(bool, translationOverlay)
    DECLARE_SETTING(bool, clipboardWatcher)
    DECLARE_SETTING(bool, clipboardSensitiveGuard)
    DECLARE_SETTING(bool, healthReminders)
    DECLARE_SETTING(int, healthIntervalMin)
    DECLARE_SETTING(QString, musicService)
    DECLARE_SETTING(bool, memoryEnabled)

    DECLARE_SETTING(bool, proactiveHelp)
    DECLARE_SETTING(bool, idleDetection)
    DECLARE_SETTING(int, idleThresholdSec)
    DECLARE_SETTING(bool, contextSuggestions)

    DECLARE_SETTING(QString, hotkeyAsk)
    DECLARE_SETTING(QString, hotkeyToggleOverlay)
    DECLARE_SETTING(QString, hotkeyToggleClipboard)

#undef DECLARE_SETTING

signals:
    void settingsChanged();

private:
    QSettings m_settings;
};
