import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6

Page {
    id: root

    title: "ЛР5 — Сборка double из битов"

    Lab5Controller {
        id: controller
        objectName: "lab5Controller"
    }

    background: Rectangle {
        color: Theme.backgroundColor
    }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    Component.onCompleted: {
        controller.build(signField.text, intField.text, fractField.text)
    }

    function applyPayload(payload) {
        const value = payload.decimal !== undefined
                      ? String(payload.decimal)
                      : (payload.value !== undefined ? String(payload.value) : "0.1")
        manualMode.checked = false
        parseMode.checked = true
        decimalField.text = value
        decimalField.validate()
        controller.parse(decimalField.text)
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        PresetBar {
            Layout.fillWidth: true
            labId: "lab5"
            currentPayload: ({ decimal: decimalField.text })
            onPresetLoaded: function(payload) { root.applyPayload(payload) }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 16

            RadioButton {
                id: manualMode
                objectName: "manualModeRadio"
                text: "Ручная сборка"
                checked: true
            }

            RadioButton {
                id: parseMode
                objectName: "parseModeRadio"
                text: "Из числа"
            }

            Item { Layout.fillWidth: true }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 8
            visible: manualMode.checked

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                ValidatedTextField {
                    id: signField
                    objectName: "signField"
                    Layout.preferredWidth: 100
                    text: "0"
                    placeholderText: "Знак: 0/1"
                    validatorCallback: function(text) {
                        return controller.validateParts(text, intField.text, fractField.text)
                    }
                }

                ValidatedTextField {
                    id: intField
                    objectName: "intField"
                    Layout.fillWidth: true
                    text: "0"
                    placeholderText: "Целая часть"
                    validatorCallback: function(text) {
                        return controller.validateParts(signField.text, text, fractField.text)
                    }
                }

                ValidatedTextField {
                    id: fractField
                    objectName: "fractField"
                    Layout.fillWidth: true
                    text: "1"
                    placeholderText: "Дробная часть (цифры)"
                    validatorCallback: function(text) {
                        return controller.validateParts(signField.text, intField.text, text)
                    }
                }

                Button {
                    id: buildButton
                    objectName: "buildButton"
                    text: "Собрать"
                    enabled: signField.errorText.length === 0
                             && intField.errorText.length === 0
                             && fractField.errorText.length === 0
                    onClicked: {
                        const ok1 = signField.validate()
                        const ok2 = intField.validate()
                        const ok3 = fractField.validate()
                        if (ok1 && ok2 && ok3)
                            controller.build(signField.text, intField.text, fractField.text)
                    }
                }
            }

            Label {
                text: "Пример: знак=0, целая=0, дробная=1, кол-во цифр=1 => 0.1"
                color: Theme.secondaryTextColor
                font.pixelSize: 12
                Layout.fillWidth: true
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            visible: parseMode.checked

            ValidatedTextField {
                id: decimalField
                objectName: "decimalField"
                Layout.fillWidth: true
                text: "0.1"
                placeholderText: "Десятичное число, например 0.1"
                validatorCallback: function(text) { return controller.validateDecimal(text) }
            }

            Button {
                id: parseButton
                objectName: "parseButton"
                text: "Разобрать"
                enabled: decimalField.errorText.length === 0
                onClicked: {
                    if (decimalField.validate())
                        controller.parse(decimalField.text)
                }
            }
        }

        Label {
            objectName: "lab5ErrorLabel"
            visible: controller.errorText.length > 0
            text: controller.errorText
            color: Theme.errorColor
            wrapMode: Text.Wrap
            Layout.fillWidth: true
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 132
            color: Theme.surfaceColor
            border.color: Theme.borderColor
            radius: 4

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 4

                Label {
                    text: "64 бита IEEE-754 double: знак (1) | экспонента (11) | мантисса (52)"
                    color: Theme.secondaryTextColor
                    font.pixelSize: 12
                    Layout.fillWidth: true
                }

                Label {
                    id: bitsLabel
                    objectName: "bitsLabel"
                    Layout.fillWidth: true
                    text: controller.bitsString.length > 0 ? controller.bitsString : "—"
                    font.family: "monospace"
                    font.pixelSize: 11
                    color: Theme.successColor
                    elide: Text.ElideRight
                }

                Flickable {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    contentWidth: bitsRow.implicitWidth
                    contentHeight: 28
                    clip: true

                    Row {
                        id: bitsRow
                        objectName: "doubleBitsRow"
                        spacing: 2

                        Repeater {
                            model: 64
                            delegate: Rectangle {
                                width: 18
                                height: 26
                                color: index === 0 ? Theme.bitSignColor : (index <= 11 ? Theme.bitExponentColor : Theme.bitMantissaColor)
                                border.color: Theme.bitBorderColor
                                border.width: 1
                                radius: 2

                                Label {
                                    anchors.centerIn: parent
                                    text: controller.bitsString.length === 64
                                          ? controller.bitsString.charAt(index) : ""
                                    color: Theme.bitCellTextColor
                                    font.pixelSize: 10
                                    font.bold: true
                                }
                            }
                        }
                    }
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 56
            color: Theme.surfaceColor
            border.color: Theme.borderColor
            radius: 4

            RowLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 12

                Label {
                    text: "Восстановленное значение:"
                    color: Theme.secondaryTextColor
                    font.pixelSize: 14
                }

                Label {
                    id: decimalValueLabel
                    objectName: "decimalValueLabel"
                    text: Number(controller.decimalValue).toLocaleString(Qt.locale("C"), 'g', 17)
                    font.pixelSize: 16
                    font.bold: true
                    color: Theme.infoColor
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 220
            color: Theme.surfaceColor
            border.color: Theme.borderColor
            radius: 4

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 4

                HorizontalHeaderView {
                    id: breakdownHeader
                    syncView: breakdownTable
                    Layout.fillWidth: true
                    clip: true

                    delegate: Rectangle {
                        implicitHeight: 28
                        color: Theme.tableHeaderColor
                        border.color: Theme.borderColor
                        Label {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            verticalAlignment: Text.AlignVCenter
                            text: model.display
                            color: Theme.textColor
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
                            return Math.max(280, breakdownTable.width * 0.5)
                        if (column === 2)
                            return Math.max(140, breakdownTable.width * 0.25)
                        return Math.max(180, breakdownTable.width * 0.25)
                    }

                    delegate: Rectangle {
                        required property int column
                        required property int row
                        required property string display

                        implicitHeight: 28
                        color: column === 1 ? Theme.surfaceAltColor : (row % 2 === 0 ? Theme.surfaceAltColor : Theme.surfaceColor)
                        border.color: Theme.borderColor
                        border.width: 1

                        Label {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 4
                            verticalAlignment: Text.AlignVCenter
                            elide: Text.ElideRight
                            font.pixelSize: 12
                            font.family: column === 1 ? "monospace" : ""
                            color: column === 1 ? Theme.successColor : Theme.textColor
                            text: display
                        }
                    }
                }
            }
        }
    }
}
