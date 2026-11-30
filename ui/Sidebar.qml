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
        { id: "lab7", title: "ЛР7" },
        { id: "settings", title: "Настройки" }
    ]

    color: Theme.sidebarColor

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

        Button {
            objectName: "aboutButton"
            Layout.fillWidth: true
            text: "О программе"
            onClicked: aboutDialog.open()
        }
    }

    Dialog {
        id: aboutDialog
        title: "О программе"
        modal: true
        standardButtons: Dialog.Ok
        anchors.centerIn: Overlay.overlay

        contentItem: ColumnLayout {
            spacing: 8
            Label {
                text: "LabSuite"
                font.pixelSize: 18
                font.bold: true
            }
            Label {
                text: "Версия: " + Qt.application.version
                color: Theme.mutedTextColor
            }
            Label {
                Layout.fillWidth: true
                Layout.preferredWidth: 360
                wrapMode: Text.Wrap
                text: "Десктопное приложение для лабораторных работ по системному программированию.\n\nБиблиотеки и инструменты: Qt 6 (QML, Quick Controls 2, Charts, Concurrent), muParser, QuickQanava, Catch2, cxx2flow, Graphviz (dot)."
            }
        }
    }
}
