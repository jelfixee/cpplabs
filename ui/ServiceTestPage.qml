import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import LabSuite 1.0

Page {
    id: root
    title: "Service Test"

    background: Rectangle { color: Theme.backgroundColor }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Label {
            text: "Parser/Validator test"
            font.pixelSize: 20
            font.bold: true
        }

        ValidatedTextField {
            id: exprField
            Layout.fillWidth: true
            placeholderText: "Enter expression, e.g. sin(pi/2)+1"
            validatorCallback: function(text) { return ValidatorService.validateExpression(text) }
            onTextEdited: root.compute()
        }

        RowLayout {
            spacing: 8
            Button {
                text: "Compute"
                onClicked: root.compute()
            }
            Label {
                text: "Result:"
                font.bold: true
            }
            Label {
                id: resultLabel
                objectName: "resultLabel"
                text: "-"
            }
        }

        Item { Layout.fillHeight: true }
    }

    function compute() {
        if (!exprField.validate()) {
            resultLabel.text = "error"
            return
        }
        const res = ParserService.evalExpression(exprField.text, {})
        if (res.ok) {
            resultLabel.text = String(res.value)
        } else {
            resultLabel.text = "error"
        }
    }
}
