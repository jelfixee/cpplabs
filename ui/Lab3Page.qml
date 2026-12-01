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
    }

    background: Rectangle { color: Theme.backgroundColor }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    // Изменение любого поля пересчитывает график и таблицу с небольшой
    // задержкой: печать числа не вызывает пересчёт на каждую клавишу.
    Timer {
        id: recomputeTimer
        interval: 220
        onTriggered: root.computePiecewise()
    }

    function inputEdited() {
        recomputeTimer.restart()
    }

    function fillSeries(series, points) {
        series.clear()
        for (let i = 0; i < points.length; ++i) {
            const p = points[i]
            if (typeof p.x === "number" && typeof p.y === "number" && isFinite(p.y))
                series.append(p.x, p.y)
        }
    }

    function currentBoundaries() {
        return [
            left1Field.text, right1Field.text,
            left2Field.text, right2Field.text,
            left3Field.text, right3Field.text
        ]
    }

    function computePiecewise() {
        const fields = [expr1Field, expr2Field, expr3Field,
                        left1Field, right1Field, left2Field, right2Field,
                        left3Field, right3Field, samplesField]
        let valid = true
        for (const field of fields)
            valid = field.validate() && valid
        if (!valid)
            return

        controller.expr1 = expr1Field.text
        controller.expr2 = expr2Field.text
        controller.expr3 = expr3Field.text
        controller.computePiecewiseWithRanges(Number(samplesField.text), root.currentBoundaries())
    }

    function analyzeName() {
        controller.fullName = nameField.text
        controller.searchLetter1 = letter1Field.text
        controller.searchLetter2 = letter2Field.text
        controller.analyzeName()
    }

    function applyPiecewisePreset(payload) {
        const defaults = controller.defaultBoundaryTexts()
        if (payload.f1 !== undefined) expr1Field.text = String(payload.f1)
        if (payload.f2 !== undefined) expr2Field.text = String(payload.f2)
        if (payload.f3 !== undefined) expr3Field.text = String(payload.f3)

        const keys = ["left1", "right1", "left2", "right2", "left3", "right3"]
        const fields = [left1Field, right1Field, left2Field, right2Field, left3Field, right3Field]
        for (let i = 0; i < keys.length; ++i) {
            fields[i].text = payload[keys[i]] !== undefined
                             ? String(payload[keys[i]]) : defaults[i]
        }
        samplesField.text = payload.samples !== undefined ? String(payload.samples) : "100"
        root.computePiecewise()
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
        const defaults = controller.defaultBoundaryTexts()
        left1Field.text = defaults[0]
        right1Field.text = defaults[1]
        left2Field.text = defaults[2]
        right2Field.text = defaults[3]
        left3Field.text = defaults[4]
        right3Field.text = defaults[5]
        letter1Field.text = controller.searchLetter1
        letter2Field.text = controller.searchLetter2
        root.computePiecewise()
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
                spacing: 8

                PresetBar {
                    Layout.fillWidth: true
                    labId: "lab3_1"
                    currentPayload: ({
                        f1: expr1Field.text,
                        f2: expr2Field.text,
                        f3: expr3Field.text,
                        left1: left1Field.text, right1: right1Field.text,
                        left2: left2Field.text, right2: right2Field.text,
                        left3: left3Field.text, right3: right3Field.text,
                        samples: samplesField.text
                    })
                    onPresetLoaded: function(payload) { root.applyPiecewisePreset(payload) }
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 6
                    columnSpacing: 8
                    rowSpacing: 2

                    Label { text: "f1(x):"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: expr1Field
                        Layout.fillWidth: true
                        validatorCallback: function(text) { return controller.validatePiecewiseExpression(text) }
                        onTextEdited: root.inputEdited()
                    }
                    Label { text: "от"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: left1Field
                        Layout.preferredWidth: 78
                        validatorCallback: function(text) { return controller.validateBoundary(text) }
                        onTextEdited: root.inputEdited()
                    }
                    Label { text: "до"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: right1Field
                        Layout.preferredWidth: 78
                        validatorCallback: function(text) { return controller.validateBoundary(text) }
                        onTextEdited: root.inputEdited()
                    }

                    Label { text: "f2(x):"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: expr2Field
                        Layout.fillWidth: true
                        validatorCallback: function(text) { return controller.validatePiecewiseExpression(text) }
                        onTextEdited: root.inputEdited()
                    }
                    Label { text: "от"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: left2Field
                        Layout.preferredWidth: 78
                        validatorCallback: function(text) { return controller.validateBoundary(text) }
                        onTextEdited: root.inputEdited()
                    }
                    Label { text: "до"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: right2Field
                        Layout.preferredWidth: 78
                        validatorCallback: function(text) { return controller.validateBoundary(text) }
                        onTextEdited: root.inputEdited()
                    }

                    Label { text: "f3(x):"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: expr3Field
                        Layout.fillWidth: true
                        validatorCallback: function(text) { return controller.validatePiecewiseExpression(text) }
                        onTextEdited: root.inputEdited()
                    }
                    Label { text: "от"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: left3Field
                        Layout.preferredWidth: 78
                        validatorCallback: function(text) { return controller.validateBoundary(text) }
                        onTextEdited: root.inputEdited()
                    }
                    Label { text: "до"; color: Theme.secondaryTextColor }
                    ValidatedTextField {
                        id: right3Field
                        Layout.preferredWidth: 78
                        validatorCallback: function(text) { return controller.validateBoundary(text) }
                        onTextEdited: root.inputEdited()
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Label {
                        objectName: "piecewiseErrorLabel"
                        visible: controller.piecewiseError.length > 0
                        text: controller.piecewiseError
                        color: Theme.errorColor
                        font.pixelSize: 12
                        wrapMode: Text.Wrap
                        Layout.fillWidth: true
                    }

                    Label { text: "Число точек:"; color: Theme.secondaryTextColor; font.pixelSize: 12 }
                    ValidatedTextField {
                        id: samplesField
                        objectName: "samplesField"
                        Layout.preferredWidth: 80
                        text: "100"
                        validatorCallback: function(text) { return controller.validateSamples(text) }
                        onTextEdited: root.inputEdited()
                    }

                    Button {
                        objectName: "computePiecewiseButton"
                        text: "Вычислить"
                        onClicked: root.computePiecewise()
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
                    Layout.minimumHeight: 200
                    antialiasing: true
                    title: "Кусочно-заданная функция"
                    titleColor: Theme.textColor
                    backgroundColor: Theme.surfaceColor
                    legend.labelColor: Theme.textColor

                    ValueAxis {
                        id: xAxis
                        min: -6.5
                        max: 6.5
                        titleText: "x"
                        labelsColor: Theme.chartLabelColor
                        gridLineColor: Theme.chartGridColor
                    }

                    ValueAxis {
                        id: yAxis
                        min: -4
                        max: 4
                        titleText: "y"
                        labelsColor: Theme.chartLabelColor
                        gridLineColor: Theme.chartGridColor
                    }

                    LineSeries {
                        id: series1
                        objectName: "series1"
                        name: "f1 [" + left1Field.text + ", " + right1Field.text + ")"
                        axisX: xAxis
                        axisY: yAxis
                        color: Theme.chartLineRed
                        width: 2
                    }

                    LineSeries {
                        id: series2
                        objectName: "series2"
                        name: "f2 [" + left2Field.text + ", " + right2Field.text + ")"
                        axisX: xAxis
                        axisY: yAxis
                        color: Theme.chartLineGreen
                        width: 2
                    }

                    LineSeries {
                        id: series3
                        objectName: "series3"
                        name: "f3 [" + left3Field.text + ", " + right3Field.text + "]"
                        axisX: xAxis
                        axisY: yAxis
                        color: Theme.chartLineBlue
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
                    Layout.preferredHeight: 200
                    Layout.minimumHeight: 150
                    color: Theme.surfaceColor
                    border.color: Theme.borderColor
                    radius: 4

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 4

                        Label {
                            text: "Значения функции на отрезке"
                            font.bold: true
                            color: Theme.textColor
                        }

                        HorizontalHeaderView {
                            id: valuesHeader
                            syncView: testPointsView
                            Layout.fillWidth: true
                            clip: true

                            delegate: Rectangle {
                                implicitHeight: 26
                                color: Theme.tableHeaderColor
                                border.color: Theme.borderColor
                                Label {
                                    anchors.fill: parent
                                    anchors.leftMargin: 6
                                    verticalAlignment: Text.AlignVCenter
                                    text: model.display
                                    color: Theme.textColor
                                    font.bold: true
                                    font.pixelSize: 11
                                }
                            }
                        }

                        TableView {
                            id: testPointsView
                            objectName: "testPointsView"
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            model: controller.tableModel
                            clip: true
                            boundsBehavior: Flickable.StopAtBounds
                            columnWidthProvider: function(column) {
                                if (column === 0) return Math.max(120, testPointsView.width * 0.24)
                                if (column === 1) return Math.max(110, testPointsView.width * 0.22)
                                return Math.max(150, testPointsView.width * 0.54)
                            }

                            delegate: Rectangle {
                                required property int column
                                required property int row
                                required property string display
                                required property string rowKind
                                required property string note

                                implicitHeight: 24
                                // Неопределённые и граничные точки выделяются цветом.
                                color: rowKind === "undefined" ? Theme.flowFailureColor
                                       : (rowKind === "boundary" ? Theme.flowDecisionColor
                                          : (row % 2 === 0 ? Theme.surfaceAltColor : Theme.surfaceColor))
                                border.color: Theme.borderColor
                                border.width: 1

                                Label {
                                    anchors.fill: parent
                                    anchors.leftMargin: 6
                                    anchors.rightMargin: 4
                                    verticalAlignment: Text.AlignVCenter
                                    elide: Text.ElideRight
                                    font.pixelSize: 11
                                    font.bold: rowKind !== "normal"
                                    color: rowKind === "normal" ? Theme.textColor : Theme.flowTextColor
                                    text: column === 2 && rowKind === "boundary"
                                          ? note + " · f(x) = " + display
                                          : display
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
                    color: Theme.errorColor
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                }

                // Результаты слева, блок-схема справа. Обе колонки делят
                // доступную ширину и сохраняют читаемый минимум при ресайзе.
                RowLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 230
                    spacing: 12

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.preferredWidth: 320
                        Layout.minimumWidth: 240
                        color: Theme.surfaceColor
                        border.color: Theme.borderColor
                        radius: 4

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 12
                            spacing: 6

                            Label { text: "Результаты анализа"; font.bold: true; font.pixelSize: 15; color: Theme.textColor }

                            Label {
                                objectName: "initialsLabel"
                                text: "Инициалы: " + (controller.initials.length > 0 ? controller.initials : "—")
                                color: Theme.textColor
                                font.pixelSize: 13
                            }

                            Label {
                                objectName: "aIndexesLabel"
                                Layout.fillWidth: true
                                wrapMode: Text.Wrap
                                text: "Индексы '" + letter1Field.text + "': " +
                                      (controller.letter1Indexes.length > 0 ? controller.letter1Indexes.join(", ") : "не найдено")
                                color: Theme.textColor
                                font.pixelSize: 13
                            }

                            Label {
                                objectName: "hasYuLabel"
                                Layout.fillWidth: true
                                wrapMode: Text.Wrap
                                text: "Индексы '" + letter2Field.text + "': " +
                                      (controller.letter2Indexes.length > 0 ? controller.letter2Indexes.join(", ") : "не найдено")
                                color: Theme.textColor
                                font.pixelSize: 13
                            }

                            Item { Layout.fillHeight: true }
                        }
                    }

                    Rectangle {
                        id: flowPane
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.preferredWidth: 420
                        Layout.minimumWidth: 260
                        color: Theme.surfaceColor
                        border.color: Theme.borderColor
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
                                color: Theme.textColor
                            }

                            Flickable {
                                id: nameFlowView
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                // Ширина контента следует за панелью: схема не выходит
                                // за границы блока и прокручивается только при необходимости.
                                contentWidth: Math.max(nameFlow.implicitWidth, nameFlow.width)
                                contentHeight: nameFlow.implicitHeight
                                clip: true

                                ColumnLayout {
                                    id: nameFlow
                                    spacing: 2
                                    width: Math.max(220, nameFlowView.width)

                                    FlowBox { caption: "Ввод ФИО"; boxColor: Theme.flowStartColor; Layout.alignment: Qt.AlignHCenter }
                                    Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: Theme.flowConnectorColor }
                                    FlowBox { caption: "Разбить на слова по пробелам"; Layout.alignment: Qt.AlignHCenter }
                                    Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: Theme.flowConnectorColor }
                                    FlowBox { caption: "Взять первые буквы → инициалы"; Layout.alignment: Qt.AlignHCenter }
                                    Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: Theme.flowConnectorColor }
                                    FlowBox {
                                        caption: "Поиск букв '" + letter1Field.text + "' и '" + letter2Field.text + "'"
                                        decision: true
                                        boxColor: Theme.flowDecisionColor
                                        Layout.alignment: Qt.AlignHCenter
                                    }
                                    Rectangle { Layout.alignment: Qt.AlignHCenter; width: 2; height: 10; color: Theme.flowConnectorColor }
                                    FlowBox { caption: "Вывести индексы и признак"; boxColor: Theme.flowSuccessColor; Layout.alignment: Qt.AlignHCenter }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
