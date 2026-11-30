import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QtCharts 6.6

Page {
    id: root

    title: "ЛР2 — Вхождение точки в область"

    property string inputError: ""

    Lab2Controller {
        id: controller
        objectName: "lab2Controller"
        pointX: xField.text
        pointY: yField.text

        onRegionPointsChanged: root.fillRegion()
        onRegionGridPointsChanged: root.fillRegionGrid()
        onPointXChanged: root.updatePoint()
        onPointYChanged: root.updatePoint()
    }

    background: Rectangle { color: "#1e1f22" }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    function fillRegion() {
        upperBoundary.clear()
        lowerBoundary.clear()
        const points = controller.regionPoints
        for (var i = 0; i < points.length; ++i) {
            upperBoundary.append(points[i].x, points[i].yUpper)
            lowerBoundary.append(points[i].x, points[i].yLower)
        }
    }

    function fillRegionGrid() {
        gridSeries.clear()
        const points = controller.regionGridPoints
        for (let i = 0; i < points.length; ++i)
            gridSeries.append(points[i].x, points[i].y)
    }

    function updatePoint() {
        pointSeries.clear()
        pointSeries.append(controller.pointX, controller.pointY)
    }

    function check() {
        const xOk = xField.validate()
        const yOk = yField.validate()
        const exprOk = exprField.validate()
        if (!xOk || !yOk || !exprOk) {
            root.inputError = "Ошибка: проверьте координаты и выражение области"
            return
        }
        root.inputError = ""
        controller.check()
    }

    function applyPayload(payload) {
        xField.text = payload.x !== undefined ? String(payload.x) : ""
        yField.text = payload.y !== undefined ? String(payload.y) : ""
        exprField.text = payload.expression !== undefined
                         ? String(payload.expression)
                         : controller.regionExpression
        xField.validate()
        yField.validate()
        exprField.validate()
        root.inputError = ""
        controller.check()
    }

    Component.onCompleted: {
        exprField.text = controller.regionExpression
        root.fillRegion()
        root.fillRegionGrid()
        root.updatePoint()
        controller.check()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        PresetBar {
            id: presetBar
            Layout.fillWidth: true
            labId: "lab2"
            currentPayload: ({
                x: xField.text,
                y: yField.text,
                expression: exprField.text
            })
            onPresetLoaded: function(payload) { root.applyPayload(payload) }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ValidatedTextField {
                id: xField
                objectName: "xField"
                Layout.fillWidth: true
                text: "0.5"
                placeholderText: "Координата x"
                validatorCallback: function(text) { return controller.validateCoordinate(text) }
            }

            ValidatedTextField {
                id: yField
                objectName: "yField"
                Layout.fillWidth: true
                text: "0"
                placeholderText: "Координата y"
                validatorCallback: function(text) { return controller.validateCoordinate(text) }
            }

            Button {
                id: checkButton
                objectName: "checkButton"
                text: "Проверить"
                onClicked: root.check()
            }
        }

        ValidatedTextField {
            id: exprField
            objectName: "regionExpressionField"
            Layout.fillWidth: true
            text: ""
            placeholderText: "Область: x^2 + y^2 <= 1 || x >= 0"
            validatorCallback: function(text) { return controller.validateRegionExpression(text) }
            onTextChanged: controller.regionExpression = text
        }

        Label {
            objectName: "resultLabel"
            Layout.fillWidth: true
            text: root.inputError.length > 0 ? root.inputError : controller.resultText
            font.pixelSize: 15
            color: root.inputError.length > 0 ? "#e57373" : "#e0e0e0"
            wrapMode: Text.Wrap
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "Поддержка выражений: ||, &&, !, ? :, x, y, pi, e"
                color: "#9e9e9e"
                font.pixelSize: 12
                Layout.fillWidth: true
            }

            Button {
                text: "Сбросить масштаб"
                onClicked: chart.zoomReset()
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 12

            ChartView {
                id: chart
                objectName: "chart"
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumWidth: 360
                Layout.minimumHeight: 280
                antialiasing: true
                title: "Область и проверяемая точка"
                titleColor: "#e0e0e0"
                backgroundColor: "#27292e"
                legend.labelColor: "#e0e0e0"

                ValueAxis {
                    id: axisX
                    min: -1.5
                    max: 1.5
                    titleText: "x"
                    labelsColor: "#dddddd"
                    gridLineColor: "#3a3d44"
                }

                ValueAxis {
                    id: axisY
                    min: -1.5
                    max: 1.5
                    titleText: "y"
                    labelsColor: "#dddddd"
                    gridLineColor: "#3a3d44"
                }

                AreaSeries {
                    id: regionSeries
                    objectName: "regionSeries"
                    name: "Область (классическая)"
                    axisX: axisX
                    axisY: axisY
                    color: "#8042a5f5"
                    borderColor: "#42a5f5"

                    upperSeries: LineSeries {
                        id: upperBoundary
                        axisX: axisX
                        axisY: axisY
                        color: "#42a5f5"
                        width: 2
                    }

                    lowerSeries: LineSeries {
                        id: lowerBoundary
                        axisX: axisX
                        axisY: axisY
                        color: "#42a5f5"
                        width: 2
                    }
                }

                ScatterSeries {
                    id: gridSeries
                    objectName: "regionGridPoints"
                    name: "Область по выражению"
                    axisX: axisX
                    axisY: axisY
                    color: "#66bb6a"
                    markerSize: 5
                }

                ScatterSeries {
                    id: pointSeries
                    objectName: "pointSeries"
                    name: "Точка"
                    axisX: axisX
                    axisY: axisY
                    color: "#ef5350"
                    markerSize: 14
                }

                MouseArea {
                    anchors.fill: parent
                    onWheel: function(wheel) {
                        if (wheel.angleDelta.y > 0)
                            chart.zoomIn()
                        else
                            chart.zoomOut()
                        wheel.accepted = true
                    }
                }
            }

            ColumnLayout {
                Layout.preferredWidth: 300
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 6

                Label {
                    text: "Блок-схема алгоритма"
                    font.bold: true
                    font.pixelSize: 14
                    color: "#e0e0e0"
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#27292e"
                    border.color: "#3a3d44"
                    border.width: 1
                    radius: 4
                    clip: true

                    Flickable {
                        anchors.fill: parent
                        anchors.margins: 8
                        contentWidth: flowColumn.implicitWidth
                        contentHeight: flowColumn.implicitHeight
                        clip: true

                        ColumnLayout {
                            id: flowColumn
                            spacing: 2
                            width: 250

                            FlowBox { caption: "Начало"; boxColor: "#455a64"; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: "#78909c" }
                            FlowBox { caption: "Ввод x, y и выражения области"; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: "#78909c" }
                            FlowBox { caption: "Вычислить F(x, y)"; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: "#78909c" }
                            FlowBox {
                                caption: "F(x, y) != 0 ?"
                                decision: true
                                boxColor: "#6d4c41"
                                Layout.alignment: Qt.AlignHCenter
                            }
                            RowLayout {
                                Layout.alignment: Qt.AlignHCenter
                                spacing: 12
                                Label { text: "да"; color: "#a5d6a7"; font.pixelSize: 11 }
                                Label { text: "нет"; color: "#ef9a9a"; font.pixelSize: 11 }
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 8
                                FlowBox {
                                    Layout.fillWidth: true
                                    caption: "Точка внутри области"
                                    boxColor: "#2e7d32"
                                }
                                FlowBox {
                                    Layout.fillWidth: true
                                    caption: "Точка вне области"
                                    boxColor: "#c62828"
                                }
                            }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: "#78909c" }
                            FlowBox { caption: "Вывод результата"; boxColor: "#455a64"; Layout.alignment: Qt.AlignHCenter }
                        }
                    }
                }
            }
        }
    }
}
