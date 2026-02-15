#include "input/ClipboardMonitor.h"

#include <QClipboard>
#include <QGuiApplication>

ClipboardMonitor::ClipboardMonitor(QObject *parent) : QObject(parent) {
    if (QClipboard *clipboard = QGuiApplication::clipboard()) {
        connect(clipboard, &QClipboard::dataChanged, this, &ClipboardMonitor::onClipboardDataChanged);
    }
}

bool ClipboardMonitor::enabled() const {
    return m_enabled;
}

void ClipboardMonitor::setEnabled(bool value) {
    if (m_enabled == value) {
        return;
    }
    m_enabled = value;
    emit enabledChanged();
}

void ClipboardMonitor::onClipboardDataChanged() {
    if (!m_enabled) {
        return;
    }

    QClipboard *clipboard = QGuiApplication::clipboard();
    if (!clipboard) {
        return;
    }

    const QString content = clipboard->text();
    if (content.isEmpty() || content == m_lastContent) {
        return;
    }

    m_lastContent = content;
    emit clipboardChanged(content);
}
