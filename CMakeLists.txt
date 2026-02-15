cmake_minimum_required(VERSION 3.20)
project(kaori VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    QuickControls2
    Network
    Sql
)

qt_standard_project_setup(REQUIRES 6.5)

set(KAORI_SOURCES
    src/main.cpp
    src/AppController.cpp
    src/capture/ScreenCaptureService.cpp
    src/platform/WindowDetector.cpp
    src/input/HotkeyManager.cpp
    src/input/ClipboardMonitor.cpp
    src/io/FileSystemReader.cpp
    src/sidecar/SidecarBridge.cpp
    src/llm/LLMHttpClient.cpp
    src/settings/SettingsManager.cpp
    src/services/HealthReminderService.cpp
    src/platform/ClickThrough.cpp
)

if(WIN32)
    list(APPEND KAORI_SOURCES src/platform/WindowDetector_win.cpp)
    list(APPEND KAORI_SOURCES src/platform/ClickThrough_win.cpp)
elseif(APPLE)
    list(APPEND KAORI_SOURCES src/platform/WindowDetector_mac.mm)
    list(APPEND KAORI_SOURCES src/platform/ClickThrough_mac.mm)
else()
    list(APPEND KAORI_SOURCES src/platform/WindowDetector_linux.cpp)
    list(APPEND KAORI_SOURCES src/platform/ClickThrough_linux.cpp)
endif()

qt_add_executable(kaori
    ${KAORI_SOURCES}
)

target_include_directories(kaori PRIVATE src)

qt_add_qml_module(kaori
    URI Kaori
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/CharacterView.qml
        qml/AnnotationCanvas.qml
        qml/AnswerPanel.qml
        qml/InputBar.qml
        qml/SessionStatus.qml
        qml/TutorialStepper.qml
        qml/SettingsPanel.qml
    RESOURCES
        assets/character/head_normal.png
        assets/character/head_happy.png
        assets/character/head_thinking.png
        assets/character/head_surprised.png
        assets/character/head_confused.png
        assets/character/head_waving.png
        assets/character/eyes_open.png
        assets/icons/tray_icon.png
)

target_link_libraries(kaori PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Network
    Qt6::Sql
)

if(UNIX AND NOT APPLE)
    find_package(X11 QUIET)
    if(X11_FOUND)
        target_link_libraries(kaori PRIVATE X11::X11)
    endif()
endif()

include(GNUInstallDirs)
install(TARGETS kaori RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY ai-core/ DESTINATION ${CMAKE_INSTALL_DATADIR}/kaori/ai-core)
install(DIRECTORY models/ DESTINATION ${CMAKE_INSTALL_DATADIR}/kaori/models)

option(KAORI_BUILD_TESTS "Build tests" ON)
if(KAORI_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
