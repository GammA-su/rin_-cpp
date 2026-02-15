#pragma once

#include <QObject>
#include <QStringList>
#include <QTimer>

class HealthReminderService : public QObject {
    Q_OBJECT
public:
    explicit HealthReminderService(QObject *parent = nullptr);

    void start(int intervalMinutes);
    void stop();

signals:
    void reminderTriggered(const QString &message);

private:
    QTimer m_timer;
    int m_currentIndex = 0;
    QStringList m_reminders;
};
