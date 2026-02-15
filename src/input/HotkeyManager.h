#pragma once

#include <QObject>
#include <QVariantList>

class HotkeyManager : public QObject {
    Q_OBJECT
public:
    explicit HotkeyManager(QObject *parent = nullptr);

    Q_INVOKABLE void registerHotkey(const QString &action, const QString &keyCombo);
    Q_INVOKABLE void unregisterAll();
    Q_INVOKABLE QVariantList getBindings() const;

    // Scaffold helper to exercise the pipeline without platform-native global hotkeys.
    Q_INVOKABLE void triggerAction(const QString &action);

signals:
    void hotkeyTriggered(const QString &action);

private:
    QMap<QString, QString> m_bindings;
};
