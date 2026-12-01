import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import QtCharts 6.6

Page {
    id: root

    title: "ЛР2 — Вхождение точки в область"

    property real defaultAxisMin: -5
    property real defaultAxisMax: 5
    // Ограничение от мусорных диапазонов (±61000), но свободный зум разрешён.
    property real minAxisSpan: 0.2
    property real maxAxisSpan: 500
    property int scanStepPx: 3
    // Запас вокруг видимого диапазона, чтобы при панорамировании не было пустых краёв.
    property real scanMarginFactor: 0.2

    property string inputError: ""
    property var regionBands: []

    Lab2Controller {
        id: controller
        objectName: "lab2Controller"
        pointX: xField.text
        pointY: yField.text

        onRegionContourChanged: root.refreshRegionPixels()
        onPointXChanged: root.updatePoint()
        onPointYChanged: root.updatePoint()
    }

    Connections {
        target: Theme
        function onColorsChanged() {
            regionCanvas.requestPaint()
            chart.update()
        }
    }

    Timer {
        id: contourDebounce
        interval: 250
        onTriggered: controller.regionExpression = exprField.text
    }

    // Короткий debounce для зума/панорамирования/ресайза; устаревшие результаты
    // отбрасываются в контроллере по снимку запроса.
    Timer {
        id: rangeDebounce
        interval: 40
        onTriggered: root.commitAxisRange()
    }

    background: Rectangle { color: Theme.backgroundColor }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    function initScanResolution() {
        const h = chart.plotArea.height > 0 ? chart.plotArea.height : regionCanvas.height
        const w = chart.plotArea.width > 0 ? chart.plotArea.width : regionCanvas.width
        controller.regionScanRows = Math.max(80, Math.round(h / scanStepPx))
        controller.regionScanColumns = Math.max(120, Math.round(w / scanStepPx))
    }

    function resetAxes() {
        axisX.min = defaultAxisMin
        axisX.max = defaultAxisMax
        axisY.min = defaultAxisMin
        axisY.max = defaultAxisMax
        rangeDebounce.stop()
        root.commitAxisRange()
    }

    function visibleRangeWithMargin() {
        const xSpan = Math.max(minAxisSpan, axisX.max - axisX.min)
        const ySpan = Math.max(minAxisSpan, axisY.max - axisY.min)
        return {
            xMin: axisX.min - xSpan * scanMarginFactor,
            xMax: axisX.max + xSpan * scanMarginFactor,
            yMin: axisY.min - ySpan * scanMarginFactor,
            yMax: axisY.max + ySpan * scanMarginFactor
        }
    }

    function niceStep(span) {
        const raw = Math.max(1e-12, span) / 8
        const pow10 = Math.pow(10, Math.floor(Math.log10(raw)))
        const frac = raw / pow10
        const nice = frac <= 1 ? 1 : (frac <= 2 ? 2 : (frac <= 5 ? 5 : 10))
        return nice * pow10
    }

    function updateAxisTicks() {
        axisX.tickInterval = niceStep(axisX.max - axisX.min)
        axisY.tickInterval = niceStep(axisY.max - axisY.min)
    }

    // Диапазон сканирования всегда следует за видимым. Защита только от мусора.
    function commitAxisRange() {
        const values = [axisX.min, axisX.max, axisY.min, axisY.max]
        const sane = values.every(function(value) { return isFinite(value) })
        const xSpan = axisX.max - axisX.min
        const ySpan = axisY.max - axisY.min
        if (!sane || xSpan <= 0 || ySpan <= 0
                || xSpan > maxAxisSpan || ySpan > maxAxisSpan) {
            axisX.min = defaultAxisMin
            axisX.max = defaultAxisMax
            axisY.min = defaultAxisMin
            axisY.max = defaultAxisMax
            rangeDebounce.stop()
        }
        root.updateAxisTicks()
        const r = root.visibleRangeWithMargin()
        controller.regionXMin = r.xMin
        controller.regionXMax = r.xMax
        controller.regionYMin = r.yMin
        controller.regionYMax = r.yMax
        root.refreshRegionPixels()
    }

    function scheduleRangeUpdate() {
        rangeDebounce.restart()
        // Пока идёт пересчёт, старый контур в координатах данных перепроецируется
        // в новый видимый диапазон — холст не очищается до пустого.
        Qt.callLater(root.refreshRegionPixels)
    }

    function refreshRegionPixels() {
        if (!chart || !pointSeries)
            return

        const result = []
        const bands = controller.regionContour
        for (let i = 0; i < bands.length; ++i) {
            const upper = []
            const lower = []
            const bandUpper = bands[i].upper
            const bandLower = bands[i].lower
            for (let j = 0; j < bandUpper.length; ++j) {
                const right = chart.mapToPosition(Qt.point(bandUpper[j].x, bandUpper[j].y), pointSeries)
                const left = chart.mapToPosition(Qt.point(bandLower[j].x, bandLower[j].y), pointSeries)
                if (isFinite(right.x) && isFinite(right.y))
                    upper.push({ x: right.x, y: right.y })
                if (isFinite(left.x) && isFinite(left.y))
                    lower.push({ x: left.x, y: left.y })
            }
            if (upper.length >= 2 && lower.length >= 2)
                result.push({ upper: upper, lower: lower })
        }
        root.regionBands = result
        regionCanvas.requestPaint()
    }

    function updatePoint() {
        pointSeries.clear()
        const px = controller.pointX
        const py = controller.pointY
        if (!isFinite(px) || !isFinite(py) || Math.abs(px) > 1e6 || Math.abs(py) > 1e6)
            return
        pointSeries.append(px, py)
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
        root.resetAxes()
        controller.check()
    }

    Component.onCompleted: {
        exprField.text = controller.regionExpression
        root.updatePoint()
        controller.check()
        root.commitAxisRange()
        Qt.callLater(root.initScanResolution)
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        PresetBar {
            id: presetBar
            Layout.fillWidth: true
            labId: "lab2"
            currentPayload: ({ x: xField.text, y: yField.text, expression: exprField.text })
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
            color: root.inputError.length > 0 ? Theme.errorColor
                   : (controller.inside ? Theme.successColor : Theme.errorColor)
            wrapMode: Text.Wrap
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "Поддержка выражений: ||, &&, !, ? :, <, >, <=, >=, x, y, pi, e"
                color: Theme.secondaryTextColor
                font.pixelSize: 12
                Layout.fillWidth: true
            }

            Button {
                text: "Сбросить масштаб"
                onClicked: root.resetAxes()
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
                legend.visible: false
                backgroundColor: Theme.surfaceColor
                plotAreaColor: Theme.backgroundColor
                title: ""

                onWidthChanged: Qt.callLater(root.refreshRegionPixels)
                onHeightChanged: Qt.callLater(root.refreshRegionPixels)
                onPlotAreaChanged: Qt.callLater(root.refreshRegionPixels)

                ValueAxis {
                    id: axisX
                    min: defaultAxisMin
                    max: defaultAxisMax
                    tickType: ValueAxis.TicksDynamic
                    tickAnchor: 0
                    labelFormat: "%g"
                    labelsColor: Theme.chartLabelColor
                    gridLineColor: Theme.chartGridColor
                    color: Theme.chartAxisColor
                    lineVisible: true
                }

                ValueAxis {
                    id: axisY
                    min: defaultAxisMin
                    max: defaultAxisMax
                    tickType: ValueAxis.TicksDynamic
                    tickAnchor: 0
                    labelFormat: "%g"
                    labelsColor: Theme.chartLabelColor
                    gridLineColor: Theme.chartGridColor
                    color: Theme.chartAxisColor
                    lineVisible: true
                }

                Connections {
                    target: axisX
                    function onMinChanged() { root.scheduleRangeUpdate() }
                    function onMaxChanged() { root.scheduleRangeUpdate() }
                }
                Connections {
                    target: axisY
                    function onMinChanged() { root.scheduleRangeUpdate() }
                    function onMaxChanged() { root.scheduleRangeUpdate() }
                }

                ScatterSeries {
                    id: pointSeries
                    objectName: "pointSeries"
                    axisX: axisX
                    axisY: axisY
                    color: controller.inside ? Theme.successColor : Theme.errorColor
                    borderColor: Theme.surfaceColor
                    borderWidth: 1
                    markerSize: 10
                }

                Canvas {
                    id: regionCanvas
                    objectName: "expressionRegion"
                    x: chart.plotArea.x
                    y: chart.plotArea.y
                    width: chart.plotArea.width
                    height: chart.plotArea.height
                    clip: true
                    renderTarget: Canvas.Image

                    onPaint: function(region) {
                        const ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)

                        const bands = root.regionBands
                        if (bands.length === 0)
                            return

                        // Один Path для всех полос: один fill() исключает тёмные швы
                        // от перекрытия полупрозрачных контуров.
                        ctx.save()
                        ctx.beginPath()
                        for (let i = 0; i < bands.length; ++i) {
                            const upper = bands[i].upper
                            const lower = bands[i].lower
                            if (upper.length < 2 || lower.length < 2)
                                continue

                            // Координаты уже в пикселях plotArea (mapToPosition от chart).
                            ctx.moveTo(upper[0].x - chart.plotArea.x, upper[0].y - chart.plotArea.y)
                            for (let j = 1; j < upper.length; ++j)
                                ctx.lineTo(upper[j].x - chart.plotArea.x, upper[j].y - chart.plotArea.y)
                            for (let j = lower.length - 1; j >= 0; --j)
                                ctx.lineTo(lower[j].x - chart.plotArea.x, lower[j].y - chart.plotArea.y)
                            ctx.closePath()
                        }
                        ctx.fillStyle = Qt.rgba(Theme.accentColor.r,
                                                Theme.accentColor.g,
                                                Theme.accentColor.b, 0.28)
                        ctx.fill()

                        ctx.strokeStyle = Theme.accentColor
                        ctx.lineWidth = 2.2
                        ctx.lineJoin = "round"
                        ctx.lineCap = "round"
                        ctx.setLineDash(controller.regionDashedBorder ? [8, 6] : [])
                        for (let i = 0; i < bands.length; ++i) {
                            const upper = bands[i].upper
                            const lower = bands[i].lower
                            if (upper.length < 2 || lower.length < 2)
                                continue
                            ctx.beginPath()
                            ctx.moveTo(upper[0].x - chart.plotArea.x, upper[0].y - chart.plotArea.y)
                            for (let j = 1; j < upper.length; ++j)
                                ctx.lineTo(upper[j].x - chart.plotArea.x, upper[j].y - chart.plotArea.y)
                            ctx.stroke()
                            ctx.beginPath()
                            ctx.moveTo(lower[0].x - chart.plotArea.x, lower[0].y - chart.plotArea.y)
                            for (let j = 1; j < lower.length; ++j)
                                ctx.lineTo(lower[j].x - chart.plotArea.x, lower[j].y - chart.plotArea.y)
                            ctx.stroke()
                        }
                        ctx.restore()
                    }
                }

                Label {
                    x: chart.plotArea.x + 8
                    y: chart.plotArea.y + 6
                    width: Math.max(0, chart.plotArea.width - 16)
                    text: exprField.text.length > 0 ? exprField.text : controller.regionExpression
                    elide: Text.ElideRight
                    font.pixelSize: 12
                    color: Theme.secondaryTextColor
                    z: 2
                }

                MouseArea {
                    anchors.fill: parent
                    property point lastPos
                    property bool panning: false

                    onPressed: function(mouse) {
                        lastPos = Qt.point(mouse.x, mouse.y)
                        panning = true
                    }
                    onPositionChanged: function(mouse) {
                        if (!panning)
                            return
                        const dx = mouse.x - lastPos.x
                        const dy = mouse.y - lastPos.y
                        chart.scrollLeft(dx)
                        chart.scrollUp(dy)
                        lastPos = Qt.point(mouse.x, mouse.y)
                    }
                    onReleased: panning = false
                    onCanceled: panning = false
                    onWheel: function(wheel) {
                        const spanX = axisX.max - axisX.min
                        const spanY = axisY.max - axisY.min
                        const anchor = Qt.point(wheel.x, wheel.y)
                        const before = chart.mapToValue(anchor, pointSeries)
                        if (wheel.angleDelta.y > 0) {
                            if (spanX > minAxisSpan && spanY > minAxisSpan) {
                                axisX.min = before.x - (before.x - axisX.min) / 1.15
                                axisX.max = before.x + (axisX.max - before.x) / 1.15
                                axisY.min = before.y - (before.y - axisY.min) / 1.15
                                axisY.max = before.y + (axisY.max - before.y) / 1.15
                            }
                        } else {
                            if (spanX < maxAxisSpan && spanY < maxAxisSpan) {
                                axisX.min = before.x - (before.x - axisX.min) * 1.15
                                axisX.max = before.x + (axisX.max - before.x) * 1.15
                                axisY.min = before.y - (before.y - axisY.min) * 1.15
                                axisY.max = before.y + (axisY.max - before.y) * 1.15
                            }
                        }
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
