import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import LabSuite 1.0

Rectangle {
    id: root

    property string selectedLabId: "lab1"

    signal itemSelected(string labId)

    readonly property var labs: [
        { id: "lab1", title: "ЛР1" },
        { id: "lab2", title: "ЛР2" },
        { id: "lab3", title: "ЛР3" },
        { id: "lab4", title: "ЛР4" },
        { id: "lab5", title: "ЛР5" },
        { id: "lab6", title: "ЛР6" },
        { id: "lab7", title: "ЛР7" }
    ]

    color: "#26282d"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 4

        Label {
            Layout.fillWidth: true
            Layout.bottomMargin: 8
            text: "Лабораторные работы"
            font.pixelSize: 15
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
        }

        Repeater {
            model: root.labs

            delegate: Button {
                objectName: "labButton_" + modelData.id
                Layout.fillWidth: true
                text: modelData.title
                checkable: true
                checked: root.selectedLabId === modelData.id
                onClicked: {
                    root.selectedLabId = modelData.id
                    root.itemSelected(modelData.id)
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
    }
}
