import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6

Page {
    id: root

    title: "ЛР4 — Биты, разряды и категории символов"

    Lab4Controller {
        id: controller
        objectName: "lab4Controller"
    }

    background: Rectangle {
        color: "#1e1f22"
    }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    Component.onCompleted: {
        controller.computeHexWidth()
        controller.analyzeFloat(floatField.text)
        controller.analyzeAscii(asciiField.text)
    }

    function applyPayload(payload) {
        if (payload.mode === "hex_digits") {
            tabBar.currentIndex = 0
            controller.computeHexWidth()
            return
        }
        if (payload.mode === "ascii_category") {
            tabBar.currentIndex = 2
            asciiField.text = String(payload.value === undefined ? "A" : payload.value)
            asciiField.validate()
            controller.analyzeAscii(asciiField.text)
            return
        }
        tabBar.currentIndex = 1
        floatField.text = String(payload.value === undefined ? "2.35" : payload.value)
        floatField.validate()
        controller.analyzeFloat(floatField.text)
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        TabBar {
            id: tabBar
            objectName: "lab4TabBar"
            Layout.fillWidth: true

            TabButton { text: "4.1 Разряды int" }
            TabButton { text: "4.2 Биты float" }
            TabButton { text: "4.3 Категория ASCII" }
        }

        PresetBar {
            Layout.fillWidth: true
            labId: tabBar.currentIndex === 0 ? "lab4_1"
                   : (tabBar.currentIndex === 1 ? "lab4_2" : "lab4_3")
            currentPayload: ({
                mode: tabBar.currentIndex === 0 ? "hex_digits"
                      : (tabBar.currentIndex === 1 ? "float_bits" : "ascii_category"),
                value: tabBar.currentIndex === 1 ? floatField.text
                       : (tabBar.currentIndex === 2 ? asciiField.text : String(controller.result))
            })
            onPresetLoaded: function(payload) { root.applyPayload(payload) }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: tabBar.currentIndex

            // 4.1 — количество 16-ричных разрядов в int
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 12

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Label {
                        text: "int = 32 бита, один 16-ричный разряд = 4 бита. Цикл: a <<= 4, пока a != 0"
                        color: "#cfd2da"
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }

                    Button {
                        objectName: "computeHexWidthButton"
                        text: "Вычислить"
                        onClicked: controller.computeHexWidth()
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 12

                        Label {
                            text: "16-ричных разрядов в int"
                            font.pixelSize: 18
                            font.bold: true
                            color: "#e0e0e0"
                        }

                        Label {
                            id: hexResultLabel
                            objectName: "hexResultLabel"
                            text: controller.result + "  (16^" + controller.result + " = 2^32)"
                            font.pixelSize: 30
                            font.bold: true
                            color: "#4fc3f7"
                        }

                        Label {
                            text: "8 разрядов × 4 бита = 32 бита"
                            color: "#9e9e9e"
                            Layout.fillWidth: true
                        }

                        ScrollView {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true

                            Label {
                                width: parent.width
                                wrapMode: Text.WrapAnywhere
                                font.family: "monospace"
                                font.pixelSize: 12
                                color: "#a5d6a7"
                                text: "Двоичная:  " + (controller.radixValues["binary"] || "—") + "\n" +
                                      "Восьмеричная: " + (controller.radixValues["octal"] || "—") + "\n" +
                                      "Десятичная:  " + (controller.radixValues["decimal"] || "—") + "\n" +
                                      "16-ричная:   " + (controller.radixValues["hexadecimal"] || "—")
                            }
                        }
                    }
                }
            }

            // 4.2 — разбор float по битам
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 10

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    ValidatedTextField {
                        id: floatField
                        objectName: "floatField"
                        Layout.fillWidth: true
                        text: "2.35"
                        placeholderText: "Число float, например 2.35"
                        validatorCallback: function(text) { return controller.validateFloat(text) }
                    }

                    Button {
                        objectName: "analyzeFloatButton"
                        text: "Разобрать"
                        enabled: floatField.errorText.length === 0
                        onClicked: {
                            if (floatField.validate())
                                controller.analyzeFloat(floatField.text)
                        }
                    }
                }

                Label {
                    objectName: "floatErrorLabel"
                    visible: controller.floatError.length > 0
                    text: controller.floatError
                    color: "#e57373"
                    Layout.fillWidth: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 190
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 4

                        HorizontalHeaderView {
                            id: tableHeader
                            syncView: breakdownTable
                            Layout.fillWidth: true
                            clip: true

                            delegate: Rectangle {
                                implicitHeight: 28
                                color: "#33363d"
                                border.color: "#3a3d44"
                                Label {
                                    anchors.fill: parent
                                    anchors.leftMargin: 6
                                    verticalAlignment: Text.AlignVCenter
                                    text: model.display
                                    color: "#e0e0e0"
                                    font.bold: true
                                }
                            }
                        }

                        TableView {
                            id: breakdownTable
                            objectName: "breakdownTable"
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            model: controller.breakdownModel
                            clip: true
                            columnWidthProvider: function(column) {
                                if (column === 1)
                                    return Math.max(190, breakdownTable.width * 0.42)
                                if (column === 2)
                                    return Math.max(140, breakdownTable.width * 0.28)
                                return Math.max(170, breakdownTable.width * 0.30)
                            }

                            delegate: Rectangle {
                                required property int column
                                required property int row
                                required property string display

                                implicitHeight: 26
                                color: column === 1 ? "#242b30" : (row % 2 === 0 ? "#2b2d33" : "#27292e")
                                border.color: "#3a3d44"
                                border.width: 1

                                Label {
                                    anchors.fill: parent
                                    anchors.leftMargin: 6
                                    anchors.rightMargin: 4
                                    verticalAlignment: Text.AlignVCenter
                                    elide: Text.ElideRight
                                    font.pixelSize: 12
                                    color: column === 1 ? "#a5d6a7" : "#e0e0e0"
                                    text: display
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 92
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 4

                        Label {
                            text: "32 бита IEEE-754: знак (1) | экспонента (8) | мантисса (23)"
                            color: "#cfd2da"
                            font.pixelSize: 12
                            Layout.fillWidth: true
                        }

                        RowLayout {
                            id: bitsRow
                            objectName: "floatBitsRow"
                            Layout.fillWidth: true
                            Layout.preferredHeight: 26
                            spacing: 2

                            Repeater {
                                model: 32
                                delegate: Rectangle {
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 26
                                    Layout.leftMargin: index === 1 || index === 9 ? 6 : 0
                                    color: index === 0 ? "#5d2e2e" : (index <= 8 ? "#2c4a34" : "#294056")
                                    border.color: "#4a4e57"
                                    border.width: 1
                                    radius: 2

                                    Label {
                                        anchors.centerIn: parent
                                        text: controller.breakdown["bitsString"] === undefined
                                              ? "" : String(controller.breakdown["bitsString"]).charAt(index)
                                        color: "#f5f5f5"
                                        font.pixelSize: 11
                                        font.bold: true
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // 4.3 — категория символа ASCII по старшим 3 битам
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 12

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    ValidatedTextField {
                        id: asciiField
                        objectName: "asciiField"
                        Layout.fillWidth: true
                        text: "A"
                        placeholderText: "Символ ASCII, 8 бит (01000001) или код 0–127"
                        validatorCallback: function(text) { return controller.validateAscii(text) }
                    }

                    Button {
                        objectName: "analyzeAsciiButton"
                        text: "Определить"
                        enabled: asciiField.errorText.length === 0
                        onClicked: {
                            if (asciiField.validate())
                                controller.analyzeAscii(asciiField.text)
                        }
                    }
                }

                Label {
                    objectName: "asciiErrorLabel"
                    visible: controller.asciiError.length > 0
                    text: controller.asciiError
                    color: "#e57373"
                    Layout.fillWidth: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 12

                        Label {
                            id: asciiResultLabel
                            objectName: "asciiResultLabel"
                            font.pixelSize: 18
                            font.bold: true
                            color: controller.asciiResult ? "#ef9a9a" : "#a5d6a7"
                            text: controller.asciiCode.length === 0 ? "—"
                                  : (controller.asciiResult
                                     ? "Категория: управляющий символ / DEL (YES)"
                                     : "Категория: печатный символ (NO)")
                        }

                        Label {
                            text: "Код ASCII: " + (controller.asciiCode.length > 0 ? controller.asciiCode : "—")
                            color: "#e0e0e0"
                            font.pixelSize: 14
                        }

                        Label {
                            id: asciiBitsLabel
                            objectName: "asciiBitsLabel"
                            text: "Биты: " + (controller.bitsString.length > 0 ? controller.bitsString : "—")
                            color: "#e0e0e0"
                            font.pixelSize: 14
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 2

                            Repeater {
                                model: 8
                                delegate: Rectangle {
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 30
                                    color: index < 3 ? "#5d2e2e" : "#2c4a34"
                                    border.color: "#4a4e57"
                                    radius: 2

                                    Label {
                                        anchors.centerIn: parent
                                        text: controller.bitsString.length === 8
                                              ? controller.bitsString.charAt(index) : ""
                                        color: "#f5f5f5"
                                        font.pixelSize: 12
                                        font.bold: true
                                    }
                                }
                            }
                        }

                        Label {
                            text: "YES, если старшие 3 бита == 000 или код == 127 (DEL)"
                            color: "#9e9e9e"
                            wrapMode: Text.Wrap
                            Layout.fillWidth: true
                            font.pixelSize: 12
                        }

                        Item { Layout.fillHeight: true }
                    }
                }
            }
        }
    }
}
