import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import LabSuite 1.0

Rectangle {
    id: root

    property string labId: ""
    property var currentPayload: ({})

    signal presetLoaded(var payload)

    implicitHeight: content.implicitHeight + 16
    color: Theme.surfaceAltColor
    border.color: Theme.borderColor
    border.width: 1
    radius: 4

    function refresh() {
        const presets = PresetService.presetsForLab(root.labId)
        presetModel.clear()
        for (let i = 0; i < presets.length; ++i) {
            presetModel.append({
                presetId: presets[i].id,
                presetName: presets[i].name
            })
        }
        if (presetModel.count > 0 && presetCombo.currentIndex < 0)
            presetCombo.currentIndex = 0
        if (presetCombo.currentIndex >= presetModel.count)
            presetCombo.currentIndex = presetModel.count - 1
    }

    ListModel {
        id: presetModel
    }

    Component.onCompleted: refresh()
    onLabIdChanged: refresh()

    ColumnLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 8
        spacing: 8

        Label {
            text: "Пресеты"
            font.bold: true
            font.pixelSize: 14
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            ComboBox {
                id: presetCombo
                Layout.fillWidth: true
                model: presetModel
                textRole: "presetName"
                enabled: presetModel.count > 0
            }

            Button {
                text: "Загрузить"
                enabled: presetModel.count > 0 && presetCombo.currentIndex >= 0
                onClicked: {
                    const item = presetModel.get(presetCombo.currentIndex)
                    if (!item)
                        return
                    const preset = PresetService.getPreset(root.labId, item.presetId)
                    if (preset && preset.payload) {
                        root.presetLoaded(preset.payload)
                    }
                }
            }

            Button {
                text: "Сохранить как..."
                onClicked: saveDialog.open()
            }
        }
    }

    Dialog {
        id: saveDialog
        title: "Сохранить пресет"
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel
        anchors.centerIn: Overlay.overlay

        onAccepted: {
            const name = nameField.text.trim()
            if (name.length === 0)
                return
            const ok = PresetService.savePreset(root.labId, "", name, root.currentPayload)
            if (ok)
                root.refresh()
        }

        contentItem: ColumnLayout {
            spacing: 8
            Label { text: "Имя пресета:" }
            TextField {
                id: nameField
                Layout.preferredWidth: 280
                placeholderText: "Введите имя"
                onAccepted: saveDialog.accept()
            }
        }
    }
}
