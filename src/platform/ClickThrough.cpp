#include "ClickThrough.h"

ClickThrough::ClickThrough(QObject *parent) : QObject(parent) {}

void ClickThrough::addInteractiveRegion(const QString &id, const QRect &rect) {
    m_regions.insert(id, rect);
    update();
}

void ClickThrough::removeInteractiveRegion(const QString &id) {
    m_regions.remove(id);
    update();
}

void ClickThrough::updateInteractiveRegion(const QString &id, const QRect &rect) {
    m_regions.insert(id, rect);
    update();
}

void ClickThrough::applyToWindow(QWindow *window) {
    m_window = window;
    update();
}

void ClickThrough::update() {
    Q_UNUSED(m_window);
}
