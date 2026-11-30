import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QtCharts 6.6

Page {
    id: root

    title: "ЛР1 — Равенство функций"

    property real axisMin: controller.degrees ? -360 : -6.283185307179586
    property real axisMax: controller.degrees ? 360 : 6.283185307179586
    property string axisTitle: controller.degrees ? "x, град" : "x, рад"

    Lab1Controller {
        id: controller
        expr1: expr1Field.text
        expr2: expr2Field.text
        arg: argField.text
        degrees: degreesBox.checked

        onPoints1Changed: root.fillSeries(series1, controller.points1)
        onPoints2Changed: root.fillSeries(series2, controller.points2)
        onMarkersChanged: root.updateMarkers()
    }

    Component.onCompleted: controller.compute()

    background: Rectangle {
        color: "#1e1f22"
    }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    function fillSeries(series, points) {
        series.clear()
        for (var i = 0; i < points.length; ++i) {
            var point = points[i]
            if (typeof point.x === "number" && typeof point.y === "number") {
                series.append(point.x, point.y)
            }
        }
    }

    function updateMarkers() {
        marker1.clear()
        marker2.clear()
        verticalLine.clear()
        if (controller.points1.length === 0)
            return
        marker1.append(controller.markerX, controller.markerY1)
        marker2.append(controller.markerX, controller.markerY2)
        verticalLine.append(controller.markerX, axisY.min)
        verticalLine.append(controller.markerX, axisY.max)
    }

    function compute() {
        const firstOk = expr1Field.validate()
        const secondOk = expr2Field.validate()
        const argOk = argField.validate()
        if (!firstOk || !secondOk || !argOk) {
            resultLabel.text = "Ошибка: проверьте поля ввода"
            return
        }
        controller.compute()
    }

    function applyPayload(payload) {
        expr1Field.text = payload.expr1 !== undefined ? String(payload.expr1) : ""
        expr2Field.text = payload.expr2 !== undefined ? String(payload.expr2) : ""
        const argument = payload.arg !== undefined ? payload.arg : payload.angle
        argField.text = argument !== undefined ? String(argument) : ""
        degreesBox.checked = payload.degrees === true || payload.degrees === "true"
        expr1Field.validate()
        expr2Field.validate()
        argField.validate()
        controller.compute()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        PresetBar {
            id: presetBar
            Layout.fillWidth: true
            labId: "lab1"
            currentPayload: ({
                expr1: expr1Field.text,
                expr2: expr2Field.text,
                arg: argField.text,
                degrees: degreesBox.checked
            })
            onPresetLoaded: function(payload) { root.applyPayload(payload) }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ValidatedTextField {
                id: expr1Field
                Layout.fillWidth: true
                text: "sin(x)"
                placeholderText: "z1(x), например sin(x)"
                validatorCallback: function(text) { return controller.validateExpr1() }
            }

            ValidatedTextField {
                id: expr2Field
                Layout.fillWidth: true
                text: "cos(x)"
                placeholderText: "z2(x), например cos(x)"
                validatorCallback: function(text) { return controller.validateExpr2() }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ValidatedTextField {
                id: argField
                Layout.fillWidth: true
                text: "45"
                placeholderText: "Аргумент x"
                validatorCallback: function(text) { return controller.validateArg() }
            }

            CheckBox {
                id: degreesBox
                text: "в градусах"
                checked: true
            }

            Button {
                id: computeButton
                text: "Вычислить"
                onClicked: root.compute()
            }
        }

        Label {
            id: resultLabel
            objectName: "resultLabel"
            Layout.fillWidth: true
            text: controller.resultText
            font.pixelSize: 15
            wrapMode: Text.Wrap
            color: "#e0e0e0"
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "Точки сравнения при заданном x показаны маркерами"
                color: "#9e9e9e"
                font.pixelSize: 12
                Layout.fillWidth: true
            }

            Button {
                text: "Сбросить масштаб"
                onClicked: chart.zoomReset()
            }
        }

        ChartView {
            id: chart
            objectName: "chart"
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 240
            antialiasing: true
            title: "Графики z1(x) и z2(x)"
            titleColor: "#e0e0e0"
            backgroundColor: "#27292e"
            legend.labelColor: "#e0e0e0"

            ValueAxis {
                id: axisX
                min: root.axisMin
                max: root.axisMax
                titleText: root.axisTitle
                labelsColor: "#dddddd"
                gridLineColor: "#3a3d44"
            }

            ValueAxis {
                id: axisY
                min: -5
                max: 5
                titleText: "z"
                labelsColor: "#dddddd"
                gridLineColor: "#3a3d44"
            }

            LineSeries {
                id: series1
                objectName: "series1"
                name: "z1(x)"
                axisX: axisX
                axisY: axisY
                color: "#ef5350"
                width: 2
            }

            LineSeries {
                id: series2
                objectName: "series2"
                name: "z2(x)"
                axisX: axisX
                axisY: axisY
                color: "#42a5f5"
                width: 2
            }

            LineSeries {
                id: verticalLine
                objectName: "verticalLine"
                name: "x = заданное значение"
                axisX: axisX
                axisY: axisY
                color: "#ffb74d"
                width: 1
                style: Qt.DashLine
            }

            ScatterSeries {
                id: marker1
                objectName: "marker1"
                name: "Точка z1"
                axisX: axisX
                axisY: axisY
                color: "#ef5350"
                markerSize: 14
            }

            ScatterSeries {
                id: marker2
                objectName: "marker2"
                name: "Точка z2"
                axisX: axisX
                axisY: axisY
                color: "#42a5f5"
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
    }
}
