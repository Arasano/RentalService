import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    signal logout()

    property int currentTab: 0

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            width: 220
            Layout.fillHeight: true
            color: "#34495e"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 8

                Label { text: "Администратор"; color: "white"; font.bold: true; font.pixelSize: 18 }
                Label { text: app.currentUser; color: "#bdc3c7"; font.pixelSize: 12 }
                Item { Layout.preferredHeight: 20 }

                Repeater {
                    model: ["Инвентарь", "Аренды", "Отчёты"]
                    delegate: Button {
                        text: modelData
                        flat: true
                        Layout.fillWidth: true
                        highlighted: root.currentTab === index
                        contentItem: Label {
                            text: parent.text
                            color: parent.highlighted ? "#3498db" : "white"
                            font.bold: parent.highlighted
                        }
                        onClicked: root.currentTab = index
                    }
                }

                Item { Layout.fillHeight: true }

                Button {
                    text: "Выйти"
                    flat: true
                    Layout.fillWidth: true
                    contentItem: Label { text: parent.text; color: "#e74c3c" }
                    onClicked: root.logout()
                }
            }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: root.currentTab

            AdminEquipment {}
            AdminRentals {}
            AdminReports {}
        }
    }
}
