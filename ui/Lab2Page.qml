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
        onPointXChanged: root.updatePoint()
        onPointYChanged: root.updatePoint()
    }

    Cxx2FlowService {
        id: cxx2flowService
        objectName: "cxx2flowService"
    }

    background: Rectangle {
        color: "#1e1f22"
    }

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

    function updatePoint() {
        pointSeries.clear()
        pointSeries.append(controller.pointX, controller.pointY)
    }

    function check() {
        const xOk = xField.validate()
        const yOk = yField.validate()
        if (!xOk || !yOk) {
            root.inputError = "Ошибка: проверьте координаты"
            return
        }
        root.inputError = ""
        controller.check()
    }

    function applyPayload(payload) {
        xField.text = payload.x !== undefined ? String(payload.x) : ""
        yField.text = payload.y !== undefined ? String(payload.y) : ""
        xField.validate()
        yField.validate()
        root.inputError = ""
        controller.check()
    }

    Component.onCompleted: {
        root.fillRegion()
        root.updatePoint()
        controller.check()
        cxx2flowService.renderCode(controller.sourceCode())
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
                y: yField.text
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

        Label {
            id: resultLabel
            objectName: "resultLabel"
            Layout.fillWidth: true
            text: root.inputError.length > 0 ? root.inputError : controller.resultText
            font.pixelSize: 15
            color: root.inputError.length > 0 ? "#e57373" : "#e0e0e0"
            wrapMode: Text.Wrap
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
                    name: "Область"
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
                        if (wheel.angleDelta.y > 0) {
                            chart.zoomIn()
                        } else {
                            chart.zoomOut()
                        }
                        wheel.accepted = true
                    }
                }
            }

            ColumnLayout {
                Layout.preferredWidth: 360
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 8

                Label {
                    text: "Блок-схема кода"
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

                    Image {
                        id: flowchartImage
                        objectName: "flowchartImage"
                        anchors.fill: parent
                        anchors.margins: 8
                        source: cxx2flowService.svgPath
                        fillMode: Image.PreserveAspectFit
                        asynchronous: true
                        visible: status !== Image.Error
                    }

                    Image {
                        id: flowchartPngImage
                        objectName: "flowchartPngImage"
                        anchors.fill: parent
                        anchors.margins: 8
                        source: cxx2flowService.pngPath
                        fillMode: Image.PreserveAspectFit
                        asynchronous: true
                        visible: flowchartImage.status === Image.Error
                                 && cxx2flowService.pngPath.length > 0
                    }

                    BusyIndicator {
                        anchors.centerIn: parent
                        running: cxx2flowService.busy
                        visible: cxx2flowService.busy
                    }
                }

                Label {
                    Layout.fillWidth: true
                    text: cxx2flowService.error
                    visible: cxx2flowService.error.length > 0
                    color: "#ffb74d"
                    font.pixelSize: 12
                    wrapMode: Text.Wrap
                }
            }
        }
    }
}
