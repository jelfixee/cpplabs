import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QuickQanava as Qan

Page {
    id: root

    title: "ЛР7 — Анализ текста и дерево Хаффмана"

    Lab7Controller {
        id: controller
        objectName: "lab7Controller"
        onAnalysisFinished: root.rebuildGraph()
    }

    background: Rectangle { color: "#1e1f22" }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    Component.onCompleted: {
        applyPayload({ text: "Hello world! hello labs" })
    }

    function applyPayload(payload) {
        textArea.text = payload.text !== undefined ? String(payload.text) : ""
        controller.analyze(textArea.text)
    }

    function analyze() {
        controller.analyze(textArea.text)
    }

    function loadFile() {
        const content = controller.chooseFile()
        if (content.length > 0) {
            textArea.text = content
            controller.analyze(content)
        }
    }

    function rebuildGraph() {
        controller.buildGraph(huffmanGraph)
        controller.applyLayout(treeLayout)
        graphView.fitContentInView()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        PresetBar {
            id: presetBar
            Layout.fillWidth: true
            labId: "lab7"
            currentPayload: ({ text: textArea.text })
            onPresetLoaded: function(payload) { root.applyPayload(payload) }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Label {
                text: "Текст:"
                color: "#d0d0d0"
            }

            Button {
                text: "Загрузить файл..."
                onClicked: root.loadFile()
            }

            Button {
                id: analyzeButton
                text: controller.busy ? "Анализирую..." : "Анализировать"
                enabled: !controller.busy && textArea.text.length > 0
                onClicked: root.analyze()
            }

            Item { Layout.fillWidth: true }

            Label {
                text: "Символов: " + controller.symbolCount +
                      "  |  Слов: " + controller.wordCount +
                      "  |  Узлов дерева: " + controller.nodeCount
                color: "#9e9e9e"
                font.pixelSize: 12
            }
        }

        TextArea {
            id: textArea
            Layout.fillWidth: true
            Layout.preferredHeight: 90
            Layout.minimumHeight: 60
            placeholderText: "Введите текст или загрузите файл..."
            wrapMode: Text.WrapAnywhere
            color: "#e0e0e0"
            selectedTextColor: "#ffffff"
            selectionColor: "#1565c0"
            background: Rectangle {
                color: "#2b2d33"
                border.color: "#3a3d44"
                border.width: 1
                radius: 3
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            visible: controller.busy || controller.errorText.length > 0

            BusyIndicator {
                running: controller.busy
                visible: controller.busy
                Layout.preferredWidth: 24
                Layout.preferredHeight: 24
            }

            Label {
                Layout.fillWidth: true
                text: controller.errorText
                color: "#e57373"
                wrapMode: Text.Wrap
            }
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Horizontal

            Rectangle {
                SplitView.preferredWidth: 430
                SplitView.minimumWidth: 260
                color: "#27292e"
                border.color: "#3a3d44"
                border.width: 1
                radius: 4

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 8
                    spacing: 4

                    Label {
                        text: "Частоты символов (" + controller.symbolCount + ")"
                        color: "#d0d0d0"
                        font.bold: true
                        font.pixelSize: 13
                    }

                    HorizontalHeaderView {
                        id: charHeader
                        syncView: charTable
                        Layout.fillWidth: true
                        clip: true
                        delegate: Rectangle {
                            implicitHeight: 24
                            color: "#33363d"
                            border.color: "#3a3d44"
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display
                                color: "#e0e0e0"
                                font.bold: true
                                font.pixelSize: 11
                            }
                        }
                    }

                    TableView {
                        id: charTable
                        objectName: "charTable"
                        Layout.fillWidth: true
                        Layout.preferredHeight: 170
                        Layout.minimumHeight: 100
                        clip: true
                        model: controller.charFreqModel

                        columnWidthProvider: function(column) {
                            return column === 0 ? 60 :
                                   column === 1 ? 80 :
                                   column === 2 ? 90 : 100
                        }

                        delegate: Rectangle {
                            required property int row
                            required property int column
                            required property var display

                            implicitHeight: 22
                            color: row % 2 === 0 ? "#2b2d33" : "#27292e"
                            border.color: "#3a3d44"
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display !== undefined ? String(display) : ""
                                color: "#e0e0e0"
                                font.pixelSize: 11
                                elide: Text.ElideRight
                            }
                        }
                    }

                    Label {
                        text: "Частоты слов (" + controller.wordCount + ")"
                        color: "#d0d0d0"
                        font.bold: true
                        font.pixelSize: 13
                        Layout.topMargin: 6
                    }

                    HorizontalHeaderView {
                        id: wordHeader
                        syncView: wordTable
                        Layout.fillWidth: true
                        clip: true
                        delegate: Rectangle {
                            implicitHeight: 24
                            color: "#33363d"
                            border.color: "#3a3d44"
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display
                                color: "#e0e0e0"
                                font.bold: true
                                font.pixelSize: 11
                            }
                        }
                    }

                    TableView {
                        id: wordTable
                        objectName: "wordTable"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 100
                        clip: true
                        model: controller.wordFreqModel

                        columnWidthProvider: function(column) {
                            return column === 0 ? 170 : 100
                        }

                        delegate: Rectangle {
                            required property int row
                            required property int column
                            required property var display

                            implicitHeight: 22
                            color: row % 2 === 0 ? "#2b2d33" : "#27292e"
                            border.color: "#3a3d44"
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display !== undefined ? String(display) : ""
                                color: "#e0e0e0"
                                font.pixelSize: 11
                                elide: Text.ElideRight
                            }
                        }
                    }
                }
            }

            Rectangle {
                SplitView.fillWidth: true
                SplitView.minimumWidth: 300
                color: "#27292e"
                border.color: "#3a3d44"
                border.width: 1
                radius: 4

                Qan.GraphView {
                    id: graphView
                    objectName: "graphView"
                    anchors.fill: parent
                    navigable: true

                    graph: Qan.Graph {
                        id: huffmanGraph
                        objectName: "huffmanGraph"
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
                    text: "Дерево Хаффмана (0 — левая ветвь, 1 — правая)"
                    color: "#9e9e9e"
                    font.pixelSize: 12
                }
            }
        }
    }
}
