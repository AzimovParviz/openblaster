import QtQuick
import QtQuick.Controls

ApplicationWindow {
    width: 800
    height: 480
    visible: true

    Row {
        anchors.fill: parent

        // Sidebar menu
        Column {
            width: 150
            height: parent.height
            spacing: 10
            padding: 20

            Button {
                text: "LED control"
                onClicked: console.log("LED control clicked")
            }

            Button {
                text: "EQ control"
                onClicked: console.log("EQ control clicked")
            }
        }

        // Main content area
        Label {
            text: "hello world!"
            anchors.centerIn: parent
        }
    }
}
