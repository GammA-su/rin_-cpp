import QtQuick
import QtQuick.Controls
import QtQuick.Window

Window {
    id: companion

    visible: true
    width: 220
    height: 262
    color: "transparent"
    title: "KAORI Companion"
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool

    function updatePosition() {
        x = Screen.width - width - 16
        y = Screen.height - height - 24
    }

    Component.onCompleted: {
        updatePosition()
        appController.start()
    }

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: companion.updatePosition()
    }

    CharacterView {
        id: character
        useStoredPosition: false
        width: 200
        height: 200
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
    }

    Rectangle {
        id: settingsButton
        width: 128
        height: 42
        radius: 20
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        color: settingsMouseArea.pressed ? "#F04D6284" : "#D9313F58"
        border.color: "#90C7E3FF"
        border.width: 1

        Text {
            anchors.centerIn: parent
            text: "Settings"
            color: "white"
            font.pixelSize: 14
            font.bold: true
        }

        MouseArea {
            id: settingsMouseArea
            anchors.fill: parent
            onClicked: appController.settingsOpen = true
        }
    }

    Component {
        id: settingsWindowComponent
        Window {
            width: Screen.width
            height: Screen.height
            color: "transparent"
            flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool
            title: "KAORI Settings"

            Component.onCompleted: {
                raise()
                requestActivate()
            }

            SettingsPanel {
                anchors.fill: parent
            }
        }
    }

    Loader {
        active: appController.settingsOpen
        sourceComponent: settingsWindowComponent
    }

    Component {
        id: inputWindowComponent
        Window {
            width: Screen.width
            height: Screen.height
            color: "transparent"
            flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool
            title: "KAORI Input"

            InputBar {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 16
            }
        }
    }

    Loader {
        active: appController.inputBarOpen
        sourceComponent: inputWindowComponent
    }

    Component {
        id: answerWindowComponent
        Window {
            width: Screen.width
            height: Screen.height
            color: "transparent"
            flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool
            title: "KAORI Answer"

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: Math.min(answerText.implicitHeight + 56, parent.height * 0.35)
                color: "#D90A0A0A"
                radius: 12

                Column {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 8

                    Text {
                        text: "Current session: " + appController.currentSession
                        color: "#99FFFFFF"
                        font.pixelSize: 12
                        elide: Text.ElideRight
                    }

                    ScrollView {
                        width: parent.width
                        height: parent.height - 28

                        Text {
                            id: answerText
                            width: parent.width - 8
                            text: appController.currentAnswer
                            color: "white"
                            wrapMode: Text.Wrap
                            font.pixelSize: 15
                        }
                    }
                }

                Button {
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.margins: 8
                    text: "Close"
                    onClicked: appController.dismissAnswer()
                }
            }
        }
    }

    Loader {
        active: appController.currentAnswer.length > 0
        sourceComponent: answerWindowComponent
    }
}
