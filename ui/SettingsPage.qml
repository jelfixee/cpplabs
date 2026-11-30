import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Layouts 6.6
import LabSuite 1.0

Page {
    id: root

    title: "Настройки"

    background: Rectangle { color: "#1e1f22" }

    header: Label {
        text: root.title
        padding: 12
        font.pixelSize: 20
        font.bold: true
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Label {
            Layout.fillWidth: true
            text: "Пути к внешним инструментам сохраняются в QSettings и используются сервисами приложения."
            color: "#bdbdbd"
            wrapMode: Text.Wrap
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Внешние инструменты"

            GridLayout {
                anchors.fill: parent
                columns: 2
                columnSpacing: 12
                rowSpacing: 10

                Label { text: "Путь к cxx2flow"; color: "#d0d0d0" }
                TextField {
                    id: cxx2flowField
                    Layout.fillWidth: true
                    text: SettingsService.cxx2flowPath
                    placeholderText: "cxx2flow или абсолютный путь"
                    onEditingFinished: SettingsService.cxx2flowPath = text
                }

                Label { text: "Путь к dot (Graphviz)"; color: "#d0d0d0" }
                TextField {
                    id: dotField
                    Layout.fillWidth: true
                    text: SettingsService.dotPath
                    placeholderText: "dot или абсолютный путь"
                    onEditingFinished: SettingsService.dotPath = text
                }
            }
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Тема"

            RowLayout {
                anchors.fill: parent
                spacing: 12

                Label { text: "Режим интерфейса:"; color: "#d0d0d0" }
                ComboBox {
                    id: themeCombo
                    Layout.preferredWidth: 220
                    model: [
                        { label: "Тёмная", value: "dark" },
                        { label: "Светлая", value: "light" }
                    ]
                    textRole: "label"
                    currentIndex: SettingsService.theme === "light" ? 1 : 0
                    onActivated: {
                        const item = model[currentIndex]
                        if (item && item.value)
                            SettingsService.theme = item.value
                    }
                }
                Item { Layout.fillWidth: true }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Button {
                text: "Сбросить по умолчанию"
                onClicked: {
                    SettingsService.resetDefaults()
                    cxx2flowField.text = SettingsService.cxx2flowPath
                    dotField.text = SettingsService.dotPath
                }
            }

            Label {
                Layout.fillWidth: true
                text: "Текущая тема: " + (SettingsService.theme === "light" ? "светлая" : "тёмная")
                color: "#9e9e9e"
                horizontalAlignment: Text.AlignRight
            }
        }

        Item { Layout.fillHeight: true }
    }

    Connections {
        target: SettingsService
        function onCxx2flowPathChanged() { cxx2flowField.text = SettingsService.cxx2flowPath }
        function onDotPathChanged() { dotField.text = SettingsService.dotPath }
        function onThemeChanged() { themeCombo.currentIndex = SettingsService.theme === "light" ? 1 : 0 }
    }
}
