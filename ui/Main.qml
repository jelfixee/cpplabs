import QtQuick 6.6
import QtQuick.Controls 6.6
import QtQuick.Controls.Material 6.6
import QtQuick.Layouts 6.6
import LabSuite 1.0

ApplicationWindow {
    id: window

    property var pageComponents: ({
        lab1: lab1Component,
        lab2: lab2Component,
        lab3: lab3Component,
        lab4: lab4Component,
        lab5: lab5Component,
        lab6: lab6Component,
        lab7: lab7Component,
        settings: settingsComponent
    })

    visible: true
    width: 1024
    height: 720
    minimumWidth: 800
    minimumHeight: 600
    title: "LabSuite"
    color: Theme.backgroundColor

    // Theme — единственный источник цветов; при смене темы в настройках
    // все привязанные к нему компоненты обновляются автоматически.
    Component.onCompleted: Theme.setTheme(SettingsService.theme)

    Connections {
        target: SettingsService
        function onThemeChanged() { Theme.setTheme(SettingsService.theme) }
    }

    Material.theme: SettingsService.theme === "light" ? Material.Light : Material.Dark
    Material.accent: Theme.accentColor

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Sidebar {
            id: sidebar
            Layout.preferredWidth: 200
            Layout.minimumWidth: 160
            Layout.fillHeight: true
            onItemSelected: function(labId) {
                stackView.replace(pageComponents[labId])
            }
        }

        StackView {
            id: stackView
            objectName: "stackView"
            Layout.fillWidth: true
            Layout.fillHeight: true
            initialItem: lab1Component
        }
    }

    Component {
        id: lab1Component
        Lab1Page {}
    }

    Component {
        id: lab2Component
        Lab2Page {}
    }

    Component {
        id: lab3Component
        Lab3Page {}
    }

    Component {
        id: lab4Component
        Lab4Page {}
    }

    Component {
        id: lab5Component
        Lab5Page {}
    }

    Component {
        id: lab6Component
        Lab6Page {}
    }

    Component {
        id: lab7Component
        Lab7Page {}
    }

    Component {
        id: settingsComponent
        SettingsPage {}
    }
}
