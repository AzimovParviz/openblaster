import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Page {
    title: "LED Control"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 20

        GroupBox {
            title: "LED Color"

            ColumnLayout {
                spacing: 15

                // RGB text fields
                RowLayout {
                    Label { text: "R:" }
                    TextField {
                        id: rField
                        text: "0"
                        validator: IntValidator { bottom: 0; top: 255 }
                        Layout.preferredWidth: 80
                        onTextEdited: updatePreview()
                    }

                    Label { text: "G:" }
                    TextField {
                        id: gField
                        text: "0"
                        validator: IntValidator { bottom: 0; top: 255 }
                        Layout.preferredWidth: 80
                        onTextEdited: updatePreview()
                    }

                    Label { text: "B:" }
                    TextField {
                        id: bField
                        text: "0"
                        validator: IntValidator { bottom: 0; top: 255 }
                        Layout.preferredWidth: 80
                        onTextEdited: updatePreview()
                    }

                    Button {
                        text: "Apply"
                        onClicked: {
                            ledControl.setLedColor(
                                parseInt(rField.text),
                                parseInt(gField.text),
                                parseInt(bField.text)
                            )
                        }
                    }
                }

                // Preview
                Rectangle {
                    width: 100
                    height: 100
                    border.width: 1
                    border.color: "gray"
                    id: previewRect

                    function updatePreview() {
                        color = Qt.rgba(rField.text / 255, gField.text / 255, bField.text / 255)
                    }
                }

                // Color picker slider
                RowLayout {
                    Label { text: "Hue:" }
                    Slider {
                        id: hueSlider
                        from: 0
                        to: 360
                        value: 0
                        onValueChanged: {
                            var hsl = Qt.hsla(value / 360, saturationSlider.value, lightnessSlider.value)
                            rField.text = Math.round(Qt.rgba(hsl.r, hsl.g, hsl.b, 1) * 255)
                            gField.text = Math.round(Qt.green(Qt.rgba(hsl.r, hsl.g, hsl.b, 1)) * 255)
                            bField.text = Math.round(Qt.blue(Qt.rgba(hsl.r, hsl.g, hsl.b, 1)) * 255)
                        }
                    }
                }

                RowLayout {
                    Label { text: "Sat:" }
                    Slider {
                        id: saturationSlider
                        from: 0
                        to: 1
                        value: 1
                        stepSize: 0.01
                    }
                }

                RowLayout {
                    Label { text: "Light:" }
                    Slider {
                        id: lightnessSlider
                        from: 0
                        to: 1
                        value: 0.5
                        stepSize: 0.01
                    }
                }

                Button {
                    text: "Back"
                    onClicked: stackView.pop()
                }
            }
        }
    }
}
