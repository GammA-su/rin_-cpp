#include "services/HealthReminderService.h"

HealthReminderService::HealthReminderService(QObject *parent) : QObject(parent) {
    m_reminders = {
        QStringLiteral("Time to hydrate! Take a sip of water."),
        QStringLiteral("Check your posture! Sit up straight."),
        QStringLiteral("20-20-20: Look at something 20 feet away for 20 seconds."),
        QStringLiteral("Time to stretch! Roll your shoulders."),
        QStringLiteral("Take a deep breath. Inhale... exhale..."),
    };

    connect(&m_timer, &QTimer::timeout, this, [this]() {
        if (m_reminders.isEmpty()) {
            return;
        }

        emit reminderTriggered(m_reminders.at(m_currentIndex));
        m_currentIndex = (m_currentIndex + 1) % m_reminders.size();
    });
}

void HealthReminderService::start(int intervalMinutes) {
    const int clampedMin = qMax(1, intervalMinutes);
    m_timer.start(clampedMin * 60 * 1000);
}

void HealthReminderService::stop() {
    m_timer.stop();
}
