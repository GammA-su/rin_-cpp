#pragma once

#include <QObject>

class ClipboardMonitor : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)

public:
    explicit ClipboardMonitor(QObject *parent = nullptr);

    bool enabled() const;
    void setEnabled(bool value);

signals:
    void enabledChanged();
    void clipboardChanged(const QString &text);

private slots:
    void onClipboardDataChanged();

private:
    bool m_enabled = true;
    QString m_lastContent;
};
