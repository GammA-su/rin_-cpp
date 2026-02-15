import QtQuick
import QtQuick.Controls

Rectangle {
    id: bar
    visible: appController.tutorialActive
    width: 420
    height: 52
    radius: 26
    color: "#CC1A1A2E"

    Row {
        anchors.centerIn: parent
        spacing: 12

        Button {
            text: "Prev"
            enabled: appController.tutorialCurrentStep > 0
            onClicked: appController.tutorialPrev()
        }

        Text {
            text: "Step " + (appController.tutorialCurrentStep + 1) + " / " + appController.tutorialSteps.length
            color: "white"
            anchors.verticalCenter: parent.verticalCenter
        }

        Button {
            text: "Next"
            enabled: appController.tutorialCurrentStep < appController.tutorialSteps.length - 1
            onClicked: appController.tutorialNext()
        }

        Button {
            text: "Close"
            onClicked: appController.tutorialClose()
        }
    }
}
