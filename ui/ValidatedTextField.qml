import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import LabSuite 1.0

ColumnLayout {
    id: root

    property alias text: field.text
    property alias placeholderText: field.placeholderText
    property alias validator: field.validator
    property var validatorCallback: null
    property string errorText: ""
    property bool showError: errorText.length > 0

    signal textEdited(string text)

    spacing: 4

    function validate() {
        if (!validatorCallback) {
            errorText = ""
            return true
        }
        const result = validatorCallback(field.text)
        errorText = result || ""
        return errorText.length === 0
    }

    TextField {
        id: field
        Layout.fillWidth: true
        placeholderText: ""
        onTextEdited: {
            root.validate()
            root.textEdited(text)
        }
        background: Rectangle {
            implicitHeight: 40
            radius: 4
            color: Theme.surfaceAltColor
            border.color: root.showError ? Theme.errorColor : (field.activeFocus ? Theme.infoColor : Theme.borderColor)
            border.width: 1
        }
    }

    Label {
        Layout.fillWidth: true
        visible: root.showError
        text: root.errorText
        color: Theme.errorColor
        font.pixelSize: 12
        wrapMode: Text.Wrap
    }
}
