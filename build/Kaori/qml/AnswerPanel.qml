import QtQuick
import QtQuick.Controls

Rectangle {
    id: panel
    height: Math.min(answerText.implicitHeight + 64, parent.height * 0.4)
    color: "#D90A0A0A"
    radius: 12
    visible: appController.currentAnswer.length > 0

    Column {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 8

        Text {
            text: "Current session: " + appController.currentSession
            color: "#99FFFFFF"
            font.pixelSize: 12
            elide: Text.ElideRight
        }

        ScrollView {
            width: parent.width
            height: parent.height - 32

            Text {
                id: answerText
                width: panel.width - 32
                wrapMode: Text.Wrap
                text: appController.currentAnswer
                color: "white"
                font.pixelSize: 15
            }
        }
    }

    Button {
        text: "X"
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 8
        onClicked: appController.dismissAnswer()
    }
}
