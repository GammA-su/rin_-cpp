import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    anchors.fill: parent
    visible: appController.settingsOpen
    color: "#8C000000"
    z: 90
    focus: visible

    Keys.onEscapePressed: appController.settingsOpen = false

    MouseArea {
        anchors.fill: parent
        onClicked: appController.settingsOpen = false
    }

    Rectangle {
        id: modal
        anchors.centerIn: parent
        width: Math.min(parent.width * 0.82, 900)
        height: Math.min(parent.height * 0.84, 720)
        radius: 18
        color: "#FF151B29"
        border.color: "#3AA2D3FF"
        border.width: 1

        MouseArea {
            anchors.fill: parent
            onClicked: mouse.accepted = true
        }

        Column {
            anchors.fill: parent
            anchors.margins: 18
            spacing: 12

            Rectangle {
                width: parent.width
                height: 64
                radius: 12
                color: "#1F2A40"
                border.color: "#3A6B9B"

                Row {
                    anchors.fill: parent
                    anchors.margins: 12
                    spacing: 10

                    Rectangle {
                        width: 40
                        height: 40
                        radius: 20
                        color: "#2F4466"
                        border.color: "#6EA4E8"

                        Text {
                            anchors.centerIn: parent
                            text: "S"
                            color: "white"
                            font.pixelSize: 18
                            font.bold: true
                        }
                    }

                    Column {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 2

                        Text {
                            text: "KAORI Settings"
                            color: "white"
                            font.pixelSize: 20
                            font.bold: true
                        }

                        Text {
                            text: "Configure models, capture, modes, and hotkeys"
                            color: "#B6C5DD"
                            font.pixelSize: 12
                        }
                    }
                }
            }

            ScrollView {
                width: parent.width
                height: parent.height - 132
                clip: true

                Column {
                    id: form
                    width: parent.width
                    spacing: 14

                    GroupBox {
                        width: parent.width
                        title: "General"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 8

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Language"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.language
                                    onEditingFinished: settings.language = text
                                }
                            }

                            CheckBox {
                                text: "Start with OS"
                                checked: settings.startupWithOS
                                onToggled: settings.startupWithOS = checked
                            }
                        }
                    }

                    GroupBox {
                        width: parent.width
                        title: "LLM"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 8

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Cloud provider"; color: "white" }
                                ComboBox {
                                    id: cloudProviderCombo
                                    Layout.fillWidth: true
                                    model: ["openai", "anthropic", "other"]
                                    onActivated: settings.cloudProvider = currentText
                                    Component.onCompleted: {
                                        const idx = model.indexOf(settings.cloudProvider)
                                        currentIndex = idx >= 0 ? idx : 0
                                    }
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Cloud endpoint"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.cloudEndpoint
                                    onEditingFinished: settings.cloudEndpoint = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Cloud model"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.cloudModel
                                    onEditingFinished: settings.cloudModel = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Cloud API key"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    echoMode: TextInput.Password
                                    text: settings.cloudApiKey
                                    onEditingFinished: settings.cloudApiKey = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Local provider"; color: "white" }
                                ComboBox {
                                    id: localProviderCombo
                                    Layout.fillWidth: true
                                    model: ["ollama", "llama.cpp", "other"]
                                    onActivated: settings.localProvider = currentText
                                    Component.onCompleted: {
                                        const idx = model.indexOf(settings.localProvider)
                                        currentIndex = idx >= 0 ? idx : 0
                                    }
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Local endpoint"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.localEndpoint
                                    onEditingFinished: settings.localEndpoint = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Local model"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.localModel
                                    onEditingFinished: settings.localModel = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Local vision model"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.localVisionModel
                                    onEditingFinished: settings.localVisionModel = text
                                }
                            }
                        }
                    }

                    GroupBox {
                        width: parent.width
                        title: "Vision"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 8

                            CheckBox {
                                text: "Enable OCR"
                                checked: settings.ocrEnabled
                                onToggled: settings.ocrEnabled = checked
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Screenshot interval (sec)"; color: "white" }
                                SpinBox {
                                    from: 1
                                    to: 30
                                    value: settings.screenshotIntervalSec
                                    onValueModified: settings.screenshotIntervalSec = value
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Screenshot buffer size"; color: "white" }
                                SpinBox {
                                    from: 5
                                    to: 300
                                    value: settings.screenshotBufferSize
                                    onValueModified: settings.screenshotBufferSize = value
                                }
                            }
                        }
                    }

                    GroupBox {
                        width: parent.width
                        title: "Features"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 6

                            CheckBox { text: "Coding mode"; checked: settings.codingMode; onToggled: settings.codingMode = checked }
                            CheckBox { text: "Gaming mode"; checked: settings.gamingMode; onToggled: settings.gamingMode = checked }
                            CheckBox { text: "Work mode"; checked: settings.workMode; onToggled: settings.workMode = checked }
                            CheckBox { text: "Translation overlay"; checked: settings.translationOverlay; onToggled: settings.translationOverlay = checked }
                            CheckBox { text: "Memory enabled"; checked: settings.memoryEnabled; onToggled: settings.memoryEnabled = checked }
                            CheckBox { text: "Clipboard watcher"; checked: settings.clipboardWatcher; onToggled: settings.clipboardWatcher = checked }
                            CheckBox { text: "Clipboard sensitive guard"; checked: settings.clipboardSensitiveGuard; onToggled: settings.clipboardSensitiveGuard = checked }
                            CheckBox { text: "Health reminders"; checked: settings.healthReminders; onToggled: settings.healthReminders = checked }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Health interval (min)"; color: "white" }
                                SpinBox {
                                    from: 5
                                    to: 180
                                    value: settings.healthIntervalMin
                                    onValueModified: settings.healthIntervalMin = value
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Music service"; color: "white" }
                                ComboBox {
                                    id: musicCombo
                                    Layout.fillWidth: true
                                    model: ["spotify", "youtube_music", "none"]
                                    onActivated: settings.musicService = currentText
                                    Component.onCompleted: {
                                        const idx = model.indexOf(settings.musicService)
                                        currentIndex = idx >= 0 ? idx : 0
                                    }
                                }
                            }
                        }
                    }

                    GroupBox {
                        width: parent.width
                        title: "Ambient"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 6

                            CheckBox { text: "Proactive help"; checked: settings.proactiveHelp; onToggled: settings.proactiveHelp = checked }
                            CheckBox { text: "Idle detection"; checked: settings.idleDetection; onToggled: settings.idleDetection = checked }
                            CheckBox { text: "Context suggestions"; checked: settings.contextSuggestions; onToggled: settings.contextSuggestions = checked }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Idle threshold (sec)"; color: "white" }
                                SpinBox {
                                    from: 30
                                    to: 3600
                                    value: settings.idleThresholdSec
                                    onValueModified: settings.idleThresholdSec = value
                                }
                            }
                        }
                    }

                    GroupBox {
                        width: parent.width
                        title: "Hotkeys"

                        ColumnLayout {
                            anchors.fill: parent
                            spacing: 8

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Ask"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.hotkeyAsk
                                    onEditingFinished: settings.hotkeyAsk = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Toggle overlay"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.hotkeyToggleOverlay
                                    onEditingFinished: settings.hotkeyToggleOverlay = text
                                }
                            }

                            RowLayout {
                                Layout.fillWidth: true
                                Label { text: "Toggle clipboard"; color: "white" }
                                TextField {
                                    Layout.fillWidth: true
                                    text: settings.hotkeyToggleClipboard
                                    onEditingFinished: settings.hotkeyToggleClipboard = text
                                }
                            }
                        }
                    }
                }
            }
        }

        Button {
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 12
            text: "Close"
            onClicked: appController.settingsOpen = false
        }
    }
}
