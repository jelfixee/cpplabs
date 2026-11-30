import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QtCharts 6.6

Page {
    id: root

    title: "ЛР3 — Кусочная функция и анализ ФИО"

    Lab3Controller {
        id: controller
        objectName: "lab3Controller"
        fullName: nameField.text

        onPoints1Changed: root.fillSeries(series1, controller.points1)
        onPoints2Changed: root.fillSeries(series2, controller.points2)
        onPoints3Changed: root.fillSeries(series3, controller.points3)
        onTestPointsChanged: root.fillTestPoints()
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

    function fillSeries(series, points) {
        series.clear()
        for (let i = 0; i < points.length; ++i) {
            const p = points[i]
            if (typeof p.x === "number" && typeof p.y === "number") {
                series.append(p.x, p.y)
            }
        }
    }

    function fillTestPoints() {
        testPointsModel.clear()
        const points = controller.testPoints
        for (let i = 0; i < points.length; ++i) {
            testPointsModel.append({
                xText: Number(points[i].x).toFixed(6),
                yText: points[i].yText
            })
        }
    }

    function applyPiecewisePreset(payload) {
        controller.computePiecewise(payload.samples !== undefined ? Number(payload.samples) : 100)
    }

    function applyNamePreset(payload) {
        if (payload.fullName !== undefined) {
            nameField.text = String(payload.fullName)
        } else {
            const last = payload.lastName !== undefined ? String(payload.lastName) : ""
            const first = payload.firstName !== undefined ? String(payload.firstName) : ""
            const middle = payload.middleName !== undefined ? String(payload.middleName) : ""
            nameField.text = [last, first, middle].filter(function(p) { return p.length > 0 }).join(" ")
        }
        controller.analyzeName()
    }

    Component.onCompleted: {
        controller.computePiecewise(100)
        controller.analyzeName()
        root.fillTestPoints()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        TabBar {
            id: tabBar
            Layout.fillWidth: true

            TabButton { text: "3.1 Кусочная функция" }
            TabButton { text: "3.2 Анализ ФИО" }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: tabBar.currentIndex

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 12

                PresetBar {
                    Layout.fillWidth: true
                    labId: "lab3"
                    currentPayload: ({ mode: "piecewise", samples: 100 })
                    onPresetLoaded: function(payload) {
                        if (payload.mode === "name" || payload.fullName !== undefined || payload.lastName !== undefined) {
                            tabBar.currentIndex = 1
                            root.applyNamePreset(payload)
                        } else {
                            root.applyPiecewisePreset(payload)
                        }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Label {
                        text: "f(x) задана на [-2π, 2π] с разрывами между участками"
                        color: "#e0e0e0"
                        Layout.fillWidth: true
                        wrapMode: Text.Wrap
                    }

                    Button {
                        objectName: "computePiecewiseButton"
                        text: "Вычислить"
                        onClicked: controller.computePiecewise(100)
                    }
                }

                ChartView {
                    id: piecewiseChart
                    objectName: "piecewiseChart"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 260
                    antialiasing: true
                    title: "Кусочно-заданная функция"
                    titleColor: "#e0e0e0"
                    backgroundColor: "#27292e"
                    legend.labelColor: "#e0e0e0"

                    ValueAxis {
                        id: xAxis
                        min: -6.5
                        max: 6.5
                        titleText: "x"
                        labelsColor: "#dddddd"
                        gridLineColor: "#3a3d44"
                    }

                    ValueAxis {
                        id: yAxis
                        min: -4
                        max: 4
                        titleText: "y"
                        labelsColor: "#dddddd"
                        gridLineColor: "#3a3d44"
                    }

                    LineSeries {
                        id: series1
                        objectName: "series1"
                        name: "[-2π, -π)"
                        axisX: xAxis
                        axisY: yAxis
                        color: "#ef5350"
                        width: 2
                    }

                    LineSeries {
                        id: series2
                        objectName: "series2"
                        name: "[-π, π)"
                        axisX: xAxis
                        axisY: yAxis
                        color: "#66bb6a"
                        width: 2
                    }

                    LineSeries {
                        id: series3
                        objectName: "series3"
                        name: "[π, 2π]"
                        axisX: xAxis
                        axisY: yAxis
                        color: "#42a5f5"
                        width: 2
                    }

                    MouseArea {
                        anchors.fill: parent
                        onWheel: function(wheel) {
                            if (wheel.angleDelta.y > 0)
                                piecewiseChart.zoomIn()
                            else
                                piecewiseChart.zoomOut()
                            wheel.accepted = true
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 180
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 4

                        Label {
                            text: "Тестовые точки"
                            font.bold: true
                            color: "#e0e0e0"
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8
                            Label { text: "x"; color: "#bbbbbb"; font.bold: true; Layout.preferredWidth: 140 }
                            Label { text: "y"; color: "#bbbbbb"; font.bold: true; Layout.fillWidth: true }
                        }

                        ListView {
                            id: testPointsView
                            objectName: "testPointsView"
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true
                            model: ListModel { id: testPointsModel }
                            delegate: Rectangle {
                                width: testPointsView.width
                                height: 28
                                color: index % 2 === 0 ? "#2b2d33" : "#27292e"
                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 4
                                    anchors.rightMargin: 4
                                    spacing: 8
                                    Label { text: model.xText; color: "#e0e0e0"; Layout.preferredWidth: 140 }
                                    Label { text: model.yText; color: "#e0e0e0"; Layout.fillWidth: true }
                                }
                            }
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 12

                PresetBar {
                    Layout.fillWidth: true
                    labId: "lab3"
                    currentPayload: ({ mode: "name", fullName: nameField.text })
                    onPresetLoaded: function(payload) {
                        if (payload.mode === "piecewise" && payload.fullName === undefined && payload.lastName === undefined) {
                            tabBar.currentIndex = 0
                            root.applyPiecewisePreset(payload)
                        } else {
                            root.applyNamePreset(payload)
                        }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    TextField {
                        id: nameField
                        objectName: "nameField"
                        Layout.fillWidth: true
                        text: "Макаров Владислав Алексеевич"
                        placeholderText: "Введите ФИО"
                        onAccepted: controller.analyzeName()
                    }

                    Button {
                        id: analyzeButton
                        objectName: "analyzeButton"
                        text: "Анализировать"
                        onClicked: controller.analyzeName()
                    }
                }

                Label {
                    objectName: "nameErrorLabel"
                    visible: controller.nameError.length > 0
                    text: controller.nameError
                    color: "#e57373"
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 12

                        Label { text: "Результаты анализа"; font.bold: true; font.pixelSize: 16; color: "#e0e0e0" }

                        Label {
                            objectName: "initialsLabel"
                            text: "Инициалы: " + (controller.initials.length > 0 ? controller.initials : "—")
                            color: "#e0e0e0"
                            font.pixelSize: 14
                        }

                        Label {
                            objectName: "aIndexesLabel"
                            Layout.fillWidth: true
                            wrapMode: Text.Wrap
                            text: "Индексы 'а'/'А': " + (controller.aIndexes.length > 0 ? controller.aIndexes.join(", ") : "не найдено")
                            color: "#e0e0e0"
                            font.pixelSize: 14
                        }

                        Label {
                            objectName: "hasYuLabel"
                            text: "Содержит 'ю'/'Ю': " + (controller.hasYu ? "да" : "нет")
                            color: "#e0e0e0"
                            font.pixelSize: 14
                        }

                        Item { Layout.fillHeight: true }
                    }
                }
            }
        }
    }
}
