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
        // Контур пересчитывается в C++ только при изменении выражения.
        // Ресайз окна не вызывает ни пересчёта, ни перерисовки точек.
        onRegionContourChanged: root.fillRegionContour()
        onPointXChanged: root.updatePoint()
        onPointYChanged: root.updatePoint()
    }

    // Защита от пересчёта на каждую нажатую клавишу: геометрия области
    // обновляется с небольшой задержкой и только если текст действительно изменился.
    Timer {
        id: contourDebounce
        interval: 250
        onTriggered: controller.regionExpression = exprField.text
    }

    background: Rectangle { color: Theme.backgroundColor }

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

    // Один замкнутый контур: две границы AreaSeries образуют сплошной полигон,
    // а линии границ рисуются отдельными сериями нормальной толщины.
    function fillRegionContour() {
        expressionUpper.clear()
        expressionLower.clear()
        const points = controller.regionContour
        for (let i = 0; i < points.length; ++i) {
            const p = points[i]
            if (!isFinite(p.yUpper) || !isFinite(p.yLower))
                continue
            expressionUpper.append(p.x, p.yUpper)
            expressionLower.append(p.x, p.yLower)
        }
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
        // Кнопка «Проверить» должна использовать самый свежий текст, даже если
        // таймер debounce ещё не сработал.
        controller.regionExpression = exprField.text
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
        controller.regionExpression = exprField.text
        controller.check()
    }

    Component.onCompleted: {
        exprField.text = controller.regionExpression
        root.fillRegion()
        root.fillRegionContour()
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
            onTextEdited: contourDebounce.restart()
        }

        Label {
            objectName: "resultLabel"
            Layout.fillWidth: true
            text: root.inputError.length > 0 ? root.inputError : controller.resultText
            font.pixelSize: 15
            color: root.inputError.length > 0 ? Theme.errorColor : Theme.textColor
            wrapMode: Text.Wrap
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "Поддержка выражений: ||, &&, !, ? :, x, y, pi, e"
                color: Theme.secondaryTextColor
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
                titleColor: Theme.textColor
                backgroundColor: Theme.surfaceColor
                legend.labelColor: Theme.textColor

                ValueAxis {
                    id: axisX
                    min: -1.5
                    max: 1.5
                    titleText: "x"
                    labelsColor: Theme.chartLabelColor
                    gridLineColor: Theme.chartGridColor
                }

                ValueAxis {
                    id: axisY
                    min: -1.5
                    max: 1.5
                    titleText: "y"
                    labelsColor: Theme.chartLabelColor
                    gridLineColor: Theme.chartGridColor
                }

                //AreaSeries {
                //    id: regionSeries
                //    objectName: "regionSeries"
                //    name: "Область (классическая)"
                //    axisX: axisX
                //    axisY: axisY
                //    color: Theme.accentSoftColor
                //    borderColor: Theme.chartLineBlue

                //    upperSeries: LineSeries {
                //        id: upperBoundary
                //        axisX: axisX
                //        axisY: axisY
                //        color: Theme.chartLineBlue
                //        width: 2
                //    }

                //    lowerSeries: LineSeries {
                //        id: lowerBoundary
                //        axisX: axisX
                //        axisY: axisY
                //        color: Theme.chartLineBlue
                //        width: 2
                //    }
                //}

                // Заливка области по выражению — цельный полигон (AreaSeries),
                // а не множество точек. Границы — отдельные линии обычной толщины.
                AreaSeries {
                    id: expressionRegionSeries
                    objectName: "expressionRegion"
                    name: "Область по выражению"
                    axisX: axisX
                    axisY: axisY
                    color: Theme.accentSoftColor
                    borderColor: Theme.accentSoftColor

                    upperSeries: LineSeries {
                        id: expressionUpper
                        axisX: axisX
                        axisY: axisY
                        color: Theme.chartLineGreen
                        width: 2
                    }

                    lowerSeries: LineSeries {
                        id: expressionLower
                        axisX: axisX
                        axisY: axisY
                        color: Theme.chartLineGreen
                        width: 2
                    }
                }

                ScatterSeries {
                    id: pointSeries
                    objectName: "pointSeries"
                    name: "Точка"
                    axisX: axisX
                    axisY: axisY
                    color: Theme.chartLineRed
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
                    color: Theme.textColor
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: Theme.surfaceColor
                    border.color: Theme.borderColor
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

                            FlowBox { caption: "Начало"; boxColor: Theme.flowStartColor; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: Theme.flowConnectorColor }
                            FlowBox { caption: "Ввод x, y и выражения области"; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: Theme.flowConnectorColor }
                            FlowBox { caption: "Вычислить F(x, y)"; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: Theme.flowConnectorColor }
                            FlowBox {
                                caption: "F(x, y) != 0 ?"
                                decision: true
                                boxColor: Theme.flowDecisionColor
                                Layout.alignment: Qt.AlignHCenter
                            }
                            RowLayout {
                                Layout.alignment: Qt.AlignHCenter
                                spacing: 12
                                Label { text: "да"; color: Theme.successColor; font.pixelSize: 11 }
                                Label { text: "нет"; color: Theme.errorColor; font.pixelSize: 11 }
                            }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 8
                                FlowBox {
                                    Layout.fillWidth: true
                                    caption: "Точка внутри области"
                                    boxColor: Theme.flowSuccessColor
                                }
                                FlowBox {
                                    Layout.fillWidth: true
                                    caption: "Точка вне области"
                                    boxColor: Theme.flowFailureColor
                                }
                            }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 12; color: Theme.flowConnectorColor }
                            FlowBox { caption: "Вывод результата"; boxColor: Theme.flowStartColor; Layout.alignment: Qt.AlignHCenter }
                        }
                    }
                }
            }
        }
    }
}
