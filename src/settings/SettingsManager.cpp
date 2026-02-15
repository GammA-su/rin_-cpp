#include "settings/SettingsManager.h"

SettingsManager::SettingsManager(QObject *parent)
    : QObject(parent), m_settings(QStringLiteral("kaori"), QStringLiteral("kaori")) {}

#define IMPLEMENT_SETTING(type, name, key, defaultValue)                            \
    type SettingsManager::name() const {                                             \
        return m_settings.value(QStringLiteral(key), QVariant::fromValue(defaultValue)).value<type>(); \
    }                                                                                 \
    void SettingsManager::set##name(const type &value) {                             \
        if (name() == value) {                                                       \
            return;                                                                   \
        }                                                                             \
        m_settings.setValue(QStringLiteral(key), QVariant::fromValue(value));        \
        emit settingsChanged();                                                       \
    }

IMPLEMENT_SETTING(int, characterX, "general/characterX", 32)
IMPLEMENT_SETTING(int, characterY, "general/characterY", 32)
IMPLEMENT_SETTING(QString, language, "general/language", QStringLiteral("en"))
IMPLEMENT_SETTING(bool, startupWithOS, "general/startupWithOS", false)

IMPLEMENT_SETTING(QString, cloudProvider, "llm/cloudProvider", QStringLiteral("openai"))
IMPLEMENT_SETTING(QString, cloudApiKey, "llm/cloudApiKey", QString())
IMPLEMENT_SETTING(QString, cloudModel, "llm/cloudModel", QStringLiteral("gpt-4o-mini"))
IMPLEMENT_SETTING(QString, cloudEndpoint, "llm/cloudEndpoint", QStringLiteral("https://api.openai.com/v1/chat/completions"))
IMPLEMENT_SETTING(QString, localProvider, "llm/localProvider", QStringLiteral("ollama"))
IMPLEMENT_SETTING(QString, localModel, "llm/localModel", QStringLiteral("llama3.1"))
IMPLEMENT_SETTING(QString, localEndpoint, "llm/localEndpoint", QStringLiteral("http://127.0.0.1:11434/api/chat"))
IMPLEMENT_SETTING(QString, localVisionModel, "llm/localVisionModel", QStringLiteral("llava"))

IMPLEMENT_SETTING(bool, ocrEnabled, "vision/ocrEnabled", false)
IMPLEMENT_SETTING(int, screenshotIntervalSec, "vision/screenshotIntervalSec", 2)
IMPLEMENT_SETTING(int, screenshotBufferSize, "vision/screenshotBufferSize", 30)

IMPLEMENT_SETTING(bool, codingMode, "features/codingMode", true)
IMPLEMENT_SETTING(bool, gamingMode, "features/gamingMode", true)
IMPLEMENT_SETTING(bool, workMode, "features/workMode", true)
IMPLEMENT_SETTING(bool, translationOverlay, "features/translationOverlay", true)
IMPLEMENT_SETTING(bool, clipboardWatcher, "features/clipboardWatcher", false)
IMPLEMENT_SETTING(bool, clipboardSensitiveGuard, "features/clipboardSensitiveGuard", true)
IMPLEMENT_SETTING(bool, healthReminders, "features/healthReminders", false)
IMPLEMENT_SETTING(int, healthIntervalMin, "features/healthIntervalMin", 45)
IMPLEMENT_SETTING(QString, musicService, "features/musicService", QStringLiteral("spotify"))
IMPLEMENT_SETTING(bool, memoryEnabled, "features/memoryEnabled", true)

IMPLEMENT_SETTING(bool, proactiveHelp, "ambient/proactiveHelp", false)
IMPLEMENT_SETTING(bool, idleDetection, "ambient/idleDetection", false)
IMPLEMENT_SETTING(int, idleThresholdSec, "ambient/idleThresholdSec", 300)
IMPLEMENT_SETTING(bool, contextSuggestions, "ambient/contextSuggestions", false)

IMPLEMENT_SETTING(QString, hotkeyAsk, "hotkeys/ask", QStringLiteral("Ctrl+Shift+Space"))
IMPLEMENT_SETTING(QString, hotkeyToggleOverlay, "hotkeys/toggleOverlay", QStringLiteral("Ctrl+Shift+O"))
IMPLEMENT_SETTING(QString, hotkeyToggleClipboard, "hotkeys/toggleClipboard", QStringLiteral("Ctrl+Shift+C"))

#undef IMPLEMENT_SETTING
