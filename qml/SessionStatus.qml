import QtQuick

Rectangle {
    width: Math.min(label.implicitWidth + 24, parent.width * 0.6)
    height: 32
    radius: 16
    color: "#AA141721"

    Text {
        id: label
        anchors.centerIn: parent
        text: "Current session: " + appController.currentSession
        color: "#E6FFFFFF"
        font.pixelSize: 13
        elide: Text.ElideRight
        width: parent.width - 16
    }
}
