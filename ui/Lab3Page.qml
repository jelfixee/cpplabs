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

    background: Rectangle { color: "#1e1f22" }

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
            if (typeof p.x === "number" && typeof p.y === "number")
                series.append(p.x, p.y)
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

    function computePiecewise(samples) {
        controller.expr1 = expr1Field.text
        controller.expr2 = expr2Field.text
        controller.expr3 = expr3Field.text
        controller.computePiecewise(samples)
    }

    function analyzeName() {
        controller.fullName = nameField.text
        controller.searchLetter1 = letter1Field.text
        controller.searchLetter2 = letter2Field.text
        controller.analyzeName()
    }

    function applyPiecewisePreset(payload) {
        if (payload.f1 !== undefined) expr1Field.text = String(payload.f1)
        if (payload.f2 !== undefined) expr2Field.text = String(payload.f2)
        if (payload.f3 !== undefined) expr3Field.text = String(payload.f3)
        root.computePiecewise(payload.samples !== undefined ? Number(payload.samples) : 100)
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
        if (payload.letter1 !== undefined) letter1Field.text = String(payload.letter1)
        if (payload.letter2 !== undefined) letter2Field.text = String(payload.letter2)
        root.analyzeName()
    }

    Component.onCompleted: {
        expr1Field.text = controller.expr1
        expr2Field.text = controller.expr2
        expr3Field.text = controller.expr3
        letter1Field.text = controller.searchLetter1
        letter2Field.text = controller.searchLetter2
        root.computePiecewise(100)
        root.analyzeName()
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
                spacing: 10

                PresetBar {
                    Layout.fillWidth: true
                    labId: "lab3_1"
                    currentPayload: ({
                        f1: expr1Field.text,
                        f2: expr2Field.text,
                        f3: expr3Field.text,
                        samples: 100
                    })
                    onPresetLoaded: function(payload) { root.applyPiecewisePreset(payload) }
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 4
                    columnSpacing: 8
                    rowSpacing: 4

                    Label { text: "f1(x):"; color: "#d0d0d0" }
                    ValidatedTextField {
                        id: expr1Field
                        Layout.fillWidth: true
                        text: ""
                        placeholderText: "[-2π, -π)"
                        validatorCallback: function(text) { return controller.validatePiecewiseExpression(text) }
                    }
                    Label { text: "f2(x):"; color: "#d0d0d0" }
                    ValidatedTextField {
                        id: expr2Field
                        Layout.fillWidth: true
                        text: ""
                        placeholderText: "[-π, π)"
                        validatorCallback: function(text) { return controller.validatePiecewiseExpression(text) }
                    }
                    Label { text: "f3(x):"; color: "#d0d0d0" }
                    ValidatedTextField {
                        id: expr3Field
                        Layout.fillWidth: true
                        Layout.columnSpan: 3
                        text: ""
                        placeholderText: "[π, 2π]"
                        validatorCallback: function(text) { return controller.validatePiecewiseExpression(text) }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Label {
                        objectName: "piecewiseErrorLabel"
                        visible: controller.piecewiseError.length > 0
                        text: controller.piecewiseError
                        color: "#e57373"
                        font.pixelSize: 12
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }

                    Button {
                        objectName: "computePiecewiseButton"
                        text: "Вычислить"
                        onClicked: root.computePiecewise(100)
                    }

                    Button {
                        text: "Сбросить масштаб"
                        onClicked: piecewiseChart.zoomReset()
                    }
                }

                ChartView {
                    id: piecewiseChart
                    objectName: "piecewiseChart"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 240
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
                    Layout.preferredHeight: 150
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
                                height: 26
                                color: index % 2 === 0 ? "#2b2d33" : "#27292e"
                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 4
                                    anchors.rightMargin: 4
                                    spacing: 8
                                    Label { text: model.xText; color: "#e0e0e0"; Layout.preferredWidth: 140; font.pixelSize: 11 }
                                    Label { text: model.yText; color: "#e0e0e0"; Layout.fillWidth: true; font.pixelSize: 11 }
                                }
                            }
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 10

                PresetBar {
                    Layout.fillWidth: true
                    labId: "lab3_2"
                    currentPayload: ({
                        fullName: nameField.text,
                        letter1: letter1Field.text,
                        letter2: letter2Field.text
                    })
                    onPresetLoaded: function(payload) { root.applyNamePreset(payload) }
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
                        onAccepted: root.analyzeName()
                    }

                    TextField {
                        id: letter1Field
                        objectName: "letter1Field"
                        Layout.preferredWidth: 60
                        text: "а"
                        maximumLength: 1
                        placeholderText: "буква 1"
                        ToolTip.visible: hovered
                        ToolTip.text: "Первая искомая буква"
                    }

                    TextField {
                        id: letter2Field
                        objectName: "letter2Field"
                        Layout.preferredWidth: 60
                        text: "ю"
                        maximumLength: 1
                        placeholderText: "буква 2"
                        ToolTip.visible: hovered
                        ToolTip.text: "Вторая искомая буква"
                    }

                    Button {
                        id: analyzeButton
                        objectName: "analyzeButton"
                        text: "Анализировать"
                        onClicked: root.analyzeName()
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
                    Layout.preferredHeight: 150
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 6

                        Label { text: "Результаты анализа"; font.bold: true; font.pixelSize: 15; color: "#e0e0e0" }

                        Label {
                            objectName: "initialsLabel"
                            text: "Инициалы: " + (controller.initials.length > 0 ? controller.initials : "—")
                            color: "#e0e0e0"
                            font.pixelSize: 13
                        }

                        Label {
                            objectName: "aIndexesLabel"
                            Layout.fillWidth: true
                            wrapMode: Text.Wrap
                            text: "Индексы '" + letter1Field.text + "': " +
                                  (controller.letter1Indexes.length > 0 ? controller.letter1Indexes.join(", ") : "не найдено")
                            color: "#e0e0e0"
                            font.pixelSize: 13
                        }

                        Label {
                            objectName: "hasYuLabel"
                            text: "Индексы '" + letter2Field.text + "': " +
                                  (controller.letter2Indexes.length > 0 ? controller.letter2Indexes.join(", ") : "не найдено")
                            color: "#e0e0e0"
                            font.pixelSize: 13
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 230
                    color: "#27292e"
                    border.color: "#3a3d44"
                    radius: 4
                    clip: true

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 4

                        Label {
                            text: "Блок-схема анализа ФИО"
                            font.bold: true
                            font.pixelSize: 13
                            color: "#e0e0e0"
                        }

                        Flickable {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            contentWidth: nameFlow.implicitWidth
                            contentHeight: nameFlow.implicitHeight
                            clip: true

                            ColumnLayout {
                                id: nameFlow
                                spacing: 2
                                width: 280

                                FlowBox { caption: "Ввод ФИО"; boxColor: "#455a64"; Layout.alignment: Qt.AlignHCenter }
                                Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: "#78909c" }
                                FlowBox { caption: "Разбить на слова по пробелам"; Layout.alignment: Qt.AlignHCenter }
                                Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: "#78909c" }
                                FlowBox { caption: "Взять первые буквы → инициалы"; Layout.alignment: Qt.AlignHCenter }
                                Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: "#78909c" }
                                FlowBox {
                                    caption: "Поиск букв '" + letter1Field.text + "' и '" + letter2Field.text + "'"
                                    decision: true
                                    boxColor: "#6d4c41"
                                    Layout.alignment: Qt.AlignHCenter
                                }
                                Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: "#78909c" }
                                FlowBox { caption: "Вывести индексы и признак"; boxColor: "#2e7d32"; Layout.alignment: Qt.AlignHCenter }
                            }
                        }
                    }
                }
            }
        }
    }
}
