import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QuickQanava as Qan

Page {
    id: root

    title: "ЛР7 — Дерево кодирования (отдельная страница)"

    property var labController: null

    background: Rectangle { color: "#1e1f22" }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    function rebuild() {
        if (!root.labController)
            return
        root.labController.buildGraph(graph)
        root.labController.applyLayout(treeLayout)
        graphView.fitContentInView()
    }

    Component.onCompleted: {
        if (root.labController)
            methodCombo.currentIndex = root.labController.method === "shannon" ? 1 : 0
        root.rebuild()
    }

    Connections {
        target: root.labController
        enabled: root.labController !== null
        function onAnalysisFinished() { root.rebuild() }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Button {
                text: "Назад"
                onClicked: StackView.view.pop()
            }

            Label { text: "Метод:"; color: "#d0d0d0" }

            ComboBox {
                id: methodCombo
                Layout.preferredWidth: 240
                model: ["Хаффман (снизу вверх)", "Шеннон–Фано (сверху вниз)"]
                onActivated: function(index) {
                    if (root.labController)
                        root.labController.setMethod(index === 1 ? "shannon" : "huffman")
                }
            }

            Button {
                text: "Вписать в экран"
                onClicked: graphView.fitContentInView()
            }

            Item { Layout.fillWidth: true }

            Label {
                text: "Узлов: " + (root.labController ? root.labController.nodeCount : 0)
                color: "#9e9e9e"
                font.pixelSize: 12
            }
        }

        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            text: root.labController ? root.labController.comparisonText : ""
            color: "#cfd2da"
            font.pixelSize: 12
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#27292e"
            border.color: "#3a3d44"
            border.width: 1
            radius: 4
            clip: true

            Qan.GraphView {
                id: graphView
                objectName: "treePageGraphView"
                anchors.fill: parent
                navigable: true

                graph: Qan.Graph {
                    id: graph
                    parent: graphView

                    Qan.OrgTreeLayout {
                        id: treeLayout
                    }
                }
            }

            Label {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.margins: 8
                z: 2
                text: "0 — левая ветвь, 1 — правая ветвь"
                color: "#616161"
                font.pixelSize: 12
            }
        }
    }
}
