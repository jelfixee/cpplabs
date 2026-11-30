import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QtCharts 6.6
import LabSuite 1.0

Page {
    id: root

    title: "ЛР6 — Дискретизация и квантование"

    Lab6Controller {
        id: controller
        objectName: "lab6Controller"
        onSeriesXChanged: root.rebuildSeries()
        onSeriesXdChanged: root.rebuildSampled()
        onSeriesXrecChanged: root.rebuildReconstructed()
        onQuantLevelsChanged: root.rebuildQuantLevels()
    }

    property real xMin: controller.a
    property real xMax: controller.b
    property real yMin: -1.5
    property real yMax: 1.5
    property string boundsError: ""

    background: Rectangle { color: Theme.backgroundColor }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    Component.onCompleted: {
        applyPayload({ expression: "sin(t)", a: "0", b: "6.28318", freq: "8", stepQuant: "0.2", method: "kotelnikov" })
    }

    function applyPayload(payload) {
        exprField.text = payload.expression !== undefined ? String(payload.expression) : "sin(t)"
        aField.text = payload.a !== undefined ? String(payload.a) : (payload.minT !== undefined ? String(payload.minT) : "0")
        bField.text = payload.b !== undefined ? String(payload.b) : (payload.maxT !== undefined ? String(payload.maxT) : "6.28318")
        freqField.text = payload.freq !== undefined ? String(payload.freq) : (payload.samples !== undefined ? String(payload.samples) : "8")
        stepQuantField.text = payload.stepQuant !== undefined ? String(payload.stepQuant) : "0.2"
        const m = payload.method !== undefined ? String(payload.method) : "kotelnikov"
        methodCombo.currentIndex = m.indexOf("spline") >= 0 || m.indexOf("сплайн") >= 0 ? 1 : 0
        if (syncController().length === 0)
            controller.compute()
    }

    function syncController() {
        controller.funcExpr = exprField.text
        // Границы могут быть выражениями с константами pi и e.
        root.boundsError = controller.setBounds(aField.text, bField.text)
        controller.freq = parseFloat(freqField.text)
        controller.stepQuant = parseFloat(stepQuantField.text)
        controller.setMethod(methodCombo.currentIndex === 1 ? "splines" : "kotelnikov")
        return root.boundsError
    }

    function compute() {
        const ok1 = exprField.validate()
        const ok2 = aField.validate()
        const ok3 = bField.validate()
        const ok4 = freqField.validate()
        const ok5 = stepQuantField.validate()
        if (!ok1 || !ok2 || !ok3 || !ok4 || !ok5) return
        if (syncController().length > 0) return
        controller.compute()
    }

    function rebuildSeries() {
        fillLineSeries(originalSeries, controller.seriesX)
        updateAxes(controller.seriesX)
    }

    function rebuildSampled() {
        fillScatterSeries(sampledSeries, controller.seriesXd)
        updateAxes(controller.seriesXd)
    }

    function rebuildReconstructed() {
        fillLineSeries(reconstructedSeries, controller.seriesXrec)
        updateAxes(controller.seriesXrec)
    }

    function rebuildQuantLevels() {
        // Remove old quant level series
        for (let i = chart.count - 1; i >= 0; --i) {
            const s = chart.series(i)
            if (s && s.objectName === "quantLevel") {
                chart.removeSeries(s)
                s.destroy()
            }
        }
        const levels = controller.quantLevels
        for (let i = 0; i < levels.length; ++i) {
            const line = levels[i]
            if (!line || line.length < 2) continue
            const ls = chart.createSeries(ChartView.SeriesTypeLine, "q" + i, axisX, axisY)
            ls.objectName = "quantLevel"
            ls.color = Theme.chartGridColor
            ls.width = 1
            ls.opacity = 0.35
            ls.useOpenGL = false
            for (let j = 0; j < line.length; ++j) {
                const p = line[j]
                if (typeof p.x === "number" && typeof p.y === "number")
                    ls.append(p.x, p.y)
            }
        }
    }

    function fillLineSeries(series, points) {
        series.clear()
        if (!points) return
        for (let i = 0; i < points.length; ++i) {
            const p = points[i]
            if (p && typeof p.x === "number" && typeof p.y === "number" && isFinite(p.y))
                series.append(p.x, p.y)
        }
    }

    function fillScatterSeries(series, points) {
        series.clear()
        if (!points) return
        for (let i = 0; i < points.length; ++i) {
            const p = points[i]
            if (p && typeof p.x === "number" && typeof p.y === "number" && isFinite(p.y))
                series.append(p.x, p.y)
        }
    }

    function updateAxes(points) {
        if (!points || points.length === 0) return
        let minX = Infinity, maxX = -Infinity, minY = Infinity, maxY = -Infinity
        const all = [controller.seriesX, controller.seriesXd, controller.seriesXrec]
        for (let s = 0; s < all.length; ++s) {
            const arr = all[s]
            if (!arr) continue
            for (let i = 0; i < arr.length; ++i) {
                const p = arr[i]
                if (!p || typeof p.x !== "number" || typeof p.y !== "number" || !isFinite(p.y)) continue
                if (p.x < minX) minX = p.x
                if (p.x > maxX) maxX = p.x
                if (p.y < minY) minY = p.y
                if (p.y > maxY) maxY = p.y
            }
        }
        if (!isFinite(minX) || !isFinite(maxX) || !isFinite(minY) || !isFinite(maxY)) return
        const padY = Math.max(0.2, (maxY - minY) * 0.1)
        axisX.min = minX
        axisX.max = maxX
        axisY.min = minY - padY
        axisY.max = maxY + padY
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        PresetBar {
            id: presetBar
            Layout.fillWidth: true
            labId: methodCombo.currentIndex === 1 ? "lab6_splines" : "lab6"
            currentPayload: ({
                expression: exprField.text,
                a: aField.text,
                b: bField.text,
                freq: freqField.text,
                stepQuant: stepQuantField.text,
                method: methodCombo.currentIndex === 1 ? "splines" : "kotelnikov"
            })
            onPresetLoaded: function(payload) { root.applyPayload(payload) }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 6
            columnSpacing: 8
            rowSpacing: 6

            Label { text: "f(t):"; color: Theme.secondaryTextColor }
            ValidatedTextField {
                id: exprField
                Layout.fillWidth: true
                Layout.columnSpan: 3
                text: "sin(t)"
                placeholderText: "например sin(t)"
                validatorCallback: function(text) { return controller.validateExpr(text) }
            }

            Label { text: "Метод:"; color: Theme.secondaryTextColor }
            ComboBox {
                id: methodCombo
                Layout.fillWidth: true
                model: ["Котельников (sinc)", "Кубические сплайны"]
                currentIndex: 0
            }

            Label { text: "a:"; color: Theme.secondaryTextColor }
            ValidatedTextField {
                id: aField
                Layout.preferredWidth: 90
                text: "0"
                placeholderText: "a"
                validatorCallback: function(text) { return controller.validateNumber(text) }
            }

            Label { text: "b:"; color: Theme.secondaryTextColor }
            ValidatedTextField {
                id: bField
                Layout.preferredWidth: 90
                text: "6.28318"
                placeholderText: "b"
                validatorCallback: function(text) { return controller.validateNumber(text) }
            }

            Label { text: "Частота:"; color: Theme.secondaryTextColor }
            ValidatedTextField {
                id: freqField
                Layout.preferredWidth: 90
                text: "8"
                placeholderText: "Гц"
                validatorCallback: function(text) {
                    const err = controller.validateNumber(text)
                    if (err.length > 0) return err
                    const v = parseFloat(text)
                    if (!(v > 0)) return "Частота должна быть > 0"
                    return ""
                }
            }

            Label { text: "Шаг квант.:"; color: Theme.secondaryTextColor }
            ValidatedTextField {
                id: stepQuantField
                Layout.preferredWidth: 90
                text: "0.2"
                placeholderText: "шаг"
                validatorCallback: function(text) {
                    const err = controller.validateNumber(text)
                    if (err.length > 0) return err
                    const v = parseFloat(text)
                    if (!(v > 0)) return "Шаг должен быть > 0"
                    return ""
                }
            }

            Button {
                id: computeButton
                text: controller.busy ? "Считаю..." : "Вычислить"
                enabled: !controller.busy
                Layout.columnSpan: 2
                Layout.fillWidth: true
                onClicked: root.compute()
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            visible: controller.busy || controller.errorText.length > 0 || root.boundsError.length > 0

            BusyIndicator {
                running: controller.busy
                visible: controller.busy
                Layout.preferredWidth: 28
                Layout.preferredHeight: 28
            }

            Label {
                Layout.fillWidth: true
                visible: controller.errorText.length > 0 || root.boundsError.length > 0
                text: controller.errorText.length > 0 ? controller.errorText : root.boundsError
                color: Theme.errorColor
                wrapMode: Text.Wrap
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 16

            Label { text: "MSE: " + controller.mse.toFixed(6); color: Theme.secondaryTextColor; font.pixelSize: 13 }
            Label { text: "Max |Δ|: " + controller.maxDelta.toFixed(6); color: Theme.secondaryTextColor; font.pixelSize: 13 }
            Label { text: "Теор. max квант.: " + controller.theorMaxDelta.toFixed(6); color: Theme.secondaryTextColor; font.pixelSize: 13 }
            Item { Layout.fillWidth: true }
            Button {
                text: "Сбросить масштаб"
                onClicked: chart.zoomReset()
            }
        }

        SplitView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical

            ChartView {
                id: chart
                SplitView.fillWidth: true
                SplitView.fillHeight: true
                SplitView.minimumHeight: 260
                antialiasing: true
                legend.visible: true
                legend.labelColor: Theme.textColor
                title: "Сигнал: исходный / дискретный / восстановленный"
                titleColor: Theme.textColor
                backgroundColor: Theme.surfaceColor
                plotAreaColor: Theme.chartPlotAreaColor

                ValueAxis {
                    id: axisX
                    min: 0
                    max: 6.28318
                    titleText: "t"
                    labelsColor: Theme.secondaryTextColor
                    gridLineColor: Theme.chartGridColor
                    color: Theme.chartLabelColor
                }

                ValueAxis {
                    id: axisY
                    min: -1.5
                    max: 1.5
                    titleText: "x(t)"
                    labelsColor: Theme.secondaryTextColor
                    gridLineColor: Theme.chartGridColor
                    color: Theme.chartLabelColor
                }

                LineSeries {
                    id: originalSeries
                    name: "Исходный"
                    axisX: axisX
                    axisY: axisY
                    color: Theme.chartLineBlue
                    width: 2
                    useOpenGL: false
                }

                LineSeries {
                    id: reconstructedSeries
                    name: "Восстановленный"
                    axisX: axisX
                    axisY: axisY
                    color: Theme.chartLineGreen
                    width: 2
                    useOpenGL: false
                }

                ScatterSeries {
                    id: sampledSeries
                    name: "Отсчёты (квант.)"
                    axisX: axisX
                    axisY: axisY
                    color: Theme.chartLineRed
                    markerSize: 8
                    borderColor: Theme.chartLineRed
                    useOpenGL: false
                }

                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    property real lastX: 0
                    property real lastY: 0

                    onPressed: function(mouse) { lastX = mouse.x; lastY = mouse.y }
                    onPositionChanged: function(mouse) {
                        if (!(mouse.buttons & Qt.LeftButton)) return
                        const dx = mouse.x - lastX
                        const dy = mouse.y - lastY
                        chart.scrollLeft(dx)
                        chart.scrollUp(dy)
                        lastX = mouse.x
                        lastY = mouse.y
                    }
                    onDoubleClicked: chart.zoomReset()

                    WheelHandler {
                        onWheel: function(wheel) {
                            const factor = wheel.angleDelta.y > 0 ? 1.25 : 0.8
                            if (factor > 1)
                                chart.zoom(factor)
                            else
                                chart.zoom(factor)
                        }
                    }
                }
            }

            Rectangle {
                SplitView.fillWidth: true
                SplitView.preferredHeight: 220
                SplitView.minimumHeight: 140
                color: Theme.surfaceColor
                border.color: Theme.borderColor
                radius: 4

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 8
                    spacing: 4

                    Label {
                        text: "Таблица отсчётов"
                        color: Theme.secondaryTextColor
                        font.bold: true
                    }

                    HorizontalHeaderView {
                        id: tableHeader
                        syncView: sampleTable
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
                                text: display
                                color: Theme.textColor
                                font.bold: true
                                font.pixelSize: 12
                            }
                        }
                    }

                    TableView {
                        id: sampleTable
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: controller.tableModel

                        columnWidthProvider: function(column) {
                            const w = sampleTable.width / 5
                            return Math.max(80, w)
                        }

                        delegate: Rectangle {
                            required property int row
                            required property int column
                            required property var display

                            implicitHeight: 24
                            color: row % 2 === 0 ? Theme.surfaceAltColor : Theme.surfaceColor
                            border.color: Theme.borderColor
                            Label {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                verticalAlignment: Text.AlignVCenter
                                color: Theme.textColor
                                font.pixelSize: 12
                                text: display !== undefined ? String(display) : ""
                                elide: Text.ElideRight
                            }
                        }
                    }
                }
            }
        }
    }

}
