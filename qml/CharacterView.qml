import QtQuick
import QtQuick.Controls
import QtQuick.Window

Item {
    id: root
    property bool useStoredPosition: true
    width: 200
    height: 200
    x: useStoredPosition ? settings.characterX : 0
    y: useStoredPosition ? settings.characterY : 0

    property string mood: "normal"
    property bool blinkClosed: false

    Component.onCompleted: {
        if (useStoredPosition) {
            // Place character above the bottom-right settings launcher.
            settings.characterX = Screen.width - width - 16
            settings.characterY = Math.max(16, Screen.height - height - 42 - 24 - 8)
        }
    }

    Rectangle {
        id: head
        anchors.fill: parent
        radius: width / 2
        color: "#F7D6C6"
        border.color: "#333333"
        border.width: 2

        SequentialAnimation on scale {
            loops: Animation.Infinite
            NumberAnimation { to: 1.02; duration: 1500; easing.type: Easing.InOutSine }
            NumberAnimation { to: 1.0; duration: 1500; easing.type: Easing.InOutSine }
        }

        Rectangle {
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 20
            width: 140
            height: 60
            radius: 30
            color: "#2B2A36"
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            spacing: 42

            Rectangle {
                width: 16
                height: root.blinkClosed ? 2 : 16
                radius: 8
                color: "#222222"
            }

            Rectangle {
                width: 16
                height: root.blinkClosed ? 2 : 16
                radius: 8
                color: "#222222"
            }
        }

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 48
            width: 44
            height: 14
            radius: 7
            color: "#E07A7A"
        }
    }

    Timer {
        interval: 3600
        running: true
        repeat: true
        onTriggered: {
            root.blinkClosed = true
            blinkReopen.start()
        }
    }

    Timer {
        id: blinkReopen
        interval: 110
        onTriggered: root.blinkClosed = false
    }

    DragHandler {
        enabled: useStoredPosition
        target: root
        onActiveChanged: {
            if (!active) {
                settings.characterX = Math.round(root.x)
                settings.characterY = Math.round(root.y)
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        onEntered: root.mood = "waving"
        onExited: root.mood = "normal"
        onClicked: appController.openInputBar()
    }
}
