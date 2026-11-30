import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QuickQanava as Qan

Page {
    id: root

    title: "ЛР7 — Анализ текста и деревья кодирования"

    Lab7Controller {
        id: controller
        objectName: "lab7Controller"
        onAnalysisFinished: root.rebuildGraph()
    }

    Component {
        id: treePageComponent
        Lab7TreePage {
            labController: controller
        }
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
        methodCombo.currentIndex = controller.method === "shannon" ? 1 : 0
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

            Label { text: "Текст:"; color: "#d0d0d0" }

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

            Label { text: "Метод:"; color: "#d0d0d0" }

            ComboBox {
                id: methodCombo
                Layout.preferredWidth: 230
                model: ["Хаффман (снизу вверх)", "Шеннон–Фано (сверху вниз)"]
                onActivated: function(index) {
                    controller.setMethod(index === 1 ? "shannon" : "huffman")
                }
            }

            Button {
                text: "Открыть диаграмму"
                onClicked: StackView.view.push(treePageComponent)
            }

            Item { Layout.fillWidth: true }

            Label {
                text: "Символов: " + controller.symbolCount +
                      "  |  Слов: " + controller.wordCount +
                      "  |  Узлов: " + controller.nodeCount
                color: "#9e9e9e"
                font.pixelSize: 12
            }
        }

        TextArea {
            id: textArea
            Layout.fillWidth: true
            Layout.preferredHeight: 80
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
            spacing: 12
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

        RowLayout {
            Layout.fillWidth: true
            spacing: 14

            Label {
                text: "Энтропия H = " + controller.entropy.toFixed(3) + " бит/символ"
                color: "#4fc3f7"
                font.pixelSize: 13
                font.bold: true
            }
            Label {
                text: "Средняя длина: Хаффман " + controller.huffmanAvgLength.toFixed(3) +
                      " | Шеннон–Фано " + controller.shannonAvgLength.toFixed(3)
                color: "#cfd2da"
                font.pixelSize: 13
            }
            Item { Layout.fillWidth: true }
        }

        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            text: controller.comparisonText
            color: "#9e9e9e"
            font.pixelSize: 11
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Horizontal

            Rectangle {
                SplitView.preferredWidth: 440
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
                        text: "Частоты и коды (" + controller.symbolCount + ")"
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
                        Layout.preferredHeight: 130
                        Layout.minimumHeight: 80
                        clip: true
                        model: controller.charFreqModel

                        columnWidthProvider: function(column) {
                            return column === 0 ? 60 : column === 1 ? 80 : column === 2 ? 90 : 100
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
                                color: column === 3 ? "#a5d6a7" : "#e0e0e0"
                                font.pixelSize: 11
                                elide: Text.ElideRight
                            }
                        }
                    }

                    Label {
                        text: "Сравнение кодов"
                        color: "#d0d0d0"
                        font.bold: true
                        font.pixelSize: 13
                        Layout.topMargin: 4
                    }

                    TableView {
                        id: codesTable
                        objectName: "codesTable"
                        Layout.fillWidth: true
                        Layout.preferredHeight: 110
                        Layout.minimumHeight: 70
                        clip: true
                        model: controller.codesModel

                        columnWidthProvider: function(column) {
                            return column === 0 ? 60 : column === 1 ? 100 : column === 2 ? 120 : 90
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
                                color: column === 1 ? "#81d4fa" : (column === 2 ? "#ffcc80" : "#e0e0e0")
                                font.pixelSize: 11
                                font.family: column === 1 || column === 2 ? "monospace" : ""
                                elide: Text.ElideRight
                            }
                        }
                    }

                    Label {
                        text: "Частоты слов (" + controller.wordCount + ")"
                        color: "#d0d0d0"
                        font.bold: true
                        font.pixelSize: 13
                        Layout.topMargin: 4
                    }

                    TableView {
                        id: wordTable
                        objectName: "wordTable"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 70
                        clip: true
                        model: controller.wordFreqModel

                        columnWidthProvider: function(column) {
                            return column === 0 ? 220 : 100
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
                clip: true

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

                Button {
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 8
                    z: 2
                    text: "Вписать"
                    onClicked: graphView.fitContentInView()
                }

                Label {
                    anchors.left: parent.left
                    anchors.bottom: parent.bottom
                    anchors.margins: 8
                    z: 2
                    text: "0 — левая ветвь, 1 — правая ветвь (чёрный текст)"
                    color: "#616161"
                    font.pixelSize: 12
                }
            }
        }
    }
}
