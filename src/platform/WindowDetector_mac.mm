#include "WindowDetector.h"

WindowInfo WindowDetector::getActiveWindow() {
    WindowInfo info;
    info.title = QStringLiteral("Unknown Window");
    info.appName = QStringLiteral("Unknown App");
    info.detectedMode = QStringLiteral("general");
    return info;
}
