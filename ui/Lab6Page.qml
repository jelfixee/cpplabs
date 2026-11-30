import QtQuick 6.6
import QtQuick.Controls 6.6
import LabSuite 1.0

Page {
    id: root

    title: "ЛР 6"

    background: Rectangle {
        color: "#1e1f22"
    }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    Rectangle {
        anchors.fill: parent
        anchors.margins: 16
        color: "#27292e"
        border.color: "#3a3d44"
        border.width: 1
    }
}
