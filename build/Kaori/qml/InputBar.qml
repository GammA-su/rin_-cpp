import QtQuick
import QtQuick.Controls

Rectangle {
    id: input
    width: parent.width * 0.6
    height: 48
    radius: 24
    color: "#CC1A1A2E"
    border.color: "#3000D4FF"
    border.width: 1
    visible: appController.inputBarOpen

    Row {
        anchors.fill: parent
        anchors.margins: 6
        spacing: 8

        Label {
            text: "KAORI"
            color: "#00D4FF"
            anchors.verticalCenter: parent.verticalCenter
        }

        TextField {
            id: textInput
            width: parent.width - 90
            height: parent.height
            color: "white"
            placeholderText: "Ask me anything..."

            onAccepted: {
                var q = text.trim()
                if (q.length > 0) {
                    appController.submitQuery(q)
                    text = ""
                }
            }

            Keys.onEscapePressed: appController.inputBarOpen = false
        }
    }

    onVisibleChanged: {
        if (visible) {
            textInput.forceActiveFocus()
        }
    }
}
