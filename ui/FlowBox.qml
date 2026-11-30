import LabSuite 1.0
import QtQuick 6.6
import QtQuick.Controls 6.6

// Простой блок блок-схемы: используется в ЛР2 и ЛР3.2 вместо cxx2flow.
Rectangle {
    id: root

    property string caption: ""
    property color boxColor: "#37474f"
    property bool decision: false

    implicitWidth: 220
    implicitHeight: decision ? 66 : 42
    radius: decision ? 8 : 5
    color: root.boxColor
    border.color: "#78909c"
    border.width: decision ? 2 : 1

    Label {
        anchors.centerIn: parent
        width: parent.width - 16
        text: root.caption
        color: "#ffffff"
        font.pixelSize: 12
        font.bold: root.decision
        wrapMode: Text.Wrap
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}
