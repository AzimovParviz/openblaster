import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    width: 800
    height: 480
    visible: true

    RowLayout {
        // Sidebar menu
        Column {
            Layout.fillWidth: true
            Layout.fillHeight: true
            width: 150
            spacing: 10
            padding: 20

            Button {
                text: "LED control"
                onClicked: stackView.push("qrc:/UI/LedControlPage.qml")
            }
        }

        // Main content area
        StackView {
            id: stackView
            Layout.fillWidth: true
            Layout.fillHeight: true
            initialItem: Label {
                text: "hello world!"
                anchors.centerIn: parent
            }
        }
    }
}
