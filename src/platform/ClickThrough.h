#pragma once

#include <QObject>
#include <QMap>
#include <QRect>

class QWindow;

class ClickThrough : public QObject {
    Q_OBJECT
public:
    explicit ClickThrough(QObject *parent = nullptr);

    Q_INVOKABLE void addInteractiveRegion(const QString &id, const QRect &rect);
    Q_INVOKABLE void removeInteractiveRegion(const QString &id);
    Q_INVOKABLE void updateInteractiveRegion(const QString &id, const QRect &rect);

    void applyToWindow(QWindow *window);
    void update();

private:
    QMap<QString, QRect> m_regions;
    QWindow *m_window = nullptr;
};
