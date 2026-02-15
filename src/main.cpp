#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>

#include "AppController.h"
#include "settings/SettingsManager.h"

int main(int argc, char *argv[]) {
    // Hyprland fallback: use XWayland backend unless explicitly disabled.
    if (!qEnvironmentVariableIsSet("KAORI_DISABLE_XCB_FALLBACK") &&
        !qEnvironmentVariableIsSet("KAORI_FORCE_WAYLAND")) {
        const QString sessionType = QString::fromUtf8(qgetenv("XDG_SESSION_TYPE")).toLower();
        const QString desktop = QString::fromUtf8(qgetenv("XDG_CURRENT_DESKTOP")).toLower();
        if (sessionType == QStringLiteral("wayland") && desktop.contains(QStringLiteral("hyprland"))) {
            qputenv("QT_QPA_PLATFORM", QByteArray("xcb"));
        }
    }

    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("kaori"));
    app.setApplicationName(QStringLiteral("kaori"));
    qInfo() << "KAORI platform:" << QGuiApplication::platformName();

    SettingsManager settings;
    AppController controller(&settings);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("appController"), &controller);
    engine.rootContext()->setContextProperty(QStringLiteral("settings"), &settings);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated, &app,
                     [&app](QObject *obj, const QUrl &) {
                         if (!obj) {
                             QCoreApplication::exit(-1);
                         }
                     },
                     Qt::QueuedConnection);

    engine.loadFromModule(QStringLiteral("Kaori"), QStringLiteral("Main"));
    return app.exec();
}
