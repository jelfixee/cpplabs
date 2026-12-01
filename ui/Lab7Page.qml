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
        nodeLabelColor: Theme.textColor
        nodeBackColor: Theme.surfaceColor
        nodeBorderColor: Theme.borderColor
        onAnalysisFinished: root.rebuildGraph()
    }

    Component {
        id: treePageComponent
        Lab7TreePage {
            labController: controller
        }
    }

    background: Rectangle { color: Theme.backgroundColor }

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
        // Программная раскладка: корень сверху, потомки по уровням ниже.
        controller.applyLayout()
        graphView.fitContentInView()
        Qt.callLater(function() { graphView.fitContentInView() })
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

            Label { text: "Текст:"; color: Theme.secondaryTextColor }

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

            Label { text: "Метод:"; color: Theme.secondaryTextColor }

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
                color: Theme.secondaryTextColor
                font.pixelSize: 12
            }
        }

        ScrollView {
            id: textScroll
            Layout.fillWidth: true
            Layout.preferredHeight: 100
            Layout.minimumHeight: 70
            clip: true

            // Вертикальный ползунок, чтобы длинный текст можно было прокручивать.
            ScrollBar.vertical: ScrollBar {
                id: textScrollBar
                parent: textScroll
                x: textScroll.mirrored ? 0 : textScroll.width - width
                y: textScroll.topPadding
                height: textScroll.availableHeight
                policy: ScrollBar.AsNeeded
                visible: size < 1.0
                width: 12
                contentItem: Rectangle {
                    implicitWidth: 6
                    implicitHeight: 40
                    radius: 3
                    color: textScrollBar.pressed
                           ? Theme.accentColor
                           : (textScrollBar.hovered ? Theme.textColor
                                                    : Theme.mutedTextColor)
                }
                background: Rectangle {
                    implicitWidth: 6
                    radius: 3
                    color: Theme.surfaceColor
                }
            }
            ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

            background: Rectangle {
                color: Theme.surfaceAltColor
                border.color: Theme.borderColor
                border.width: 1
                radius: 3
            }

            TextArea {
                id: textArea
                width: textScroll.availableWidth
                topPadding: 12
                bottomPadding: 8
                leftPadding: 10
                rightPadding: 10
                placeholderText: "Введите текст или загрузите файл..."
                wrapMode: Text.WrapAnywhere
                color: Theme.textColor
                selectedTextColor: Theme.selectedTextColor
                selectionColor: Theme.selectionColor
                background: null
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
                color: Theme.errorColor
                wrapMode: Text.Wrap
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 14

            Label {
                text: "Энтропия H = " + controller.entropy.toFixed(3) + " бит/символ"
                color: Theme.infoColor
                font.pixelSize: 13
                font.bold: true
            }
            Label {
                text: "Средняя длина: Хаффман " + controller.huffmanAvgLength.toFixed(3) +
                      " | Шеннон–Фано " + controller.shannonAvgLength.toFixed(3)
                color: Theme.secondaryTextColor
                font.pixelSize: 13
            }
            Item { Layout.fillWidth: true }
        }

        Label {
            Layout.fillWidth: true
            wrapMode: Text.Wrap
            text: controller.comparisonText
            color: Theme.secondaryTextColor
            font.pixelSize: 11
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Horizontal

            Rectangle {
                SplitView.preferredWidth: 440
                SplitView.minimumWidth: 260
                color: Theme.surfaceColor
                border.color: Theme.borderColor
                border.width: 1
                radius: 4

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 8
                    spacing: 4

                    Label {
                        text: "Частоты и коды (" + controller.symbolCount + ")"
                        color: Theme.secondaryTextColor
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
                            color: Theme.tableHeaderColor
                            border.color: Theme.borderColor
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display
                                color: Theme.textColor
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
                            color: row % 2 === 0 ? Theme.surfaceAltColor : Theme.surfaceColor
                            border.color: Theme.borderColor
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display !== undefined ? String(display) : ""
                                color: column === 3 ? Theme.successColor : Theme.textColor
                                font.pixelSize: 11
                                elide: Text.ElideRight
                            }
                        }
                    }

                    Label {
                        text: "Сравнение кодов"
                        color: Theme.secondaryTextColor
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
                            color: row % 2 === 0 ? Theme.surfaceAltColor : Theme.surfaceColor
                            border.color: Theme.borderColor
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display !== undefined ? String(display) : ""
                                color: column === 1 ? Theme.infoColor : (column === 2 ? Theme.warningColor : Theme.textColor)
                                font.pixelSize: 11
                                font.family: column === 1 || column === 2 ? "monospace" : ""
                                elide: Text.ElideRight
                            }
                        }
                    }

                    Label {
                        text: "Частоты слов (" + controller.wordCount + ")"
                        color: Theme.secondaryTextColor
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
                            color: row % 2 === 0 ? Theme.surfaceAltColor : Theme.surfaceColor
                            border.color: Theme.borderColor
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                text: display !== undefined ? String(display) : ""
                                color: Theme.textColor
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
                color: Theme.surfaceColor
                border.color: Theme.borderColor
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
                    color: Theme.secondaryTextColor
                    font.pixelSize: 12
                }
            }
        }
    }
}
