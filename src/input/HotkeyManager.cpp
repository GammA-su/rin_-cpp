#include "input/HotkeyManager.h"

HotkeyManager::HotkeyManager(QObject *parent) : QObject(parent) {
    m_bindings.insert(QStringLiteral("ask"), QStringLiteral("Ctrl+Shift+Space"));
    m_bindings.insert(QStringLiteral("toggle_overlay"), QStringLiteral("Ctrl+Shift+O"));
    m_bindings.insert(QStringLiteral("toggle_clipboard"), QStringLiteral("Ctrl+Shift+C"));
}

void HotkeyManager::registerHotkey(const QString &action, const QString &keyCombo) {
    m_bindings.insert(action, keyCombo);
}

void HotkeyManager::unregisterAll() {
    m_bindings.clear();
}

QVariantList HotkeyManager::getBindings() const {
    QVariantList list;
    for (auto it = m_bindings.cbegin(); it != m_bindings.cend(); ++it) {
        QVariantMap row;
        row.insert(QStringLiteral("action"), it.key());
        row.insert(QStringLiteral("keyCombo"), it.value());
        list.append(row);
    }
    return list;
}

void HotkeyManager::triggerAction(const QString &action) {
    if (m_bindings.contains(action)) {
        emit hotkeyTriggered(action);
    }
}
