import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property var usageData: []
    property var summary: ({})

    function refresh() {
        var from = fromField.text || "01.01.2020"
        var to = toField.text || Qt.formatDate(new Date(), "dd.MM.yyyy")
        root.summary = app.getSummary(from, to)
        root.usageData = app.getEquipmentUsage(from, to)
    }

    Component.onCompleted: refresh()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Label { text: "Отчёты"; font.pixelSize: 22; font.bold: true; color: "#2c3e50" }

        RowLayout {
            spacing: 12
            Label { text: "С:"; color: "#2c3e50" }
            TextField { id: fromField; text: "01.01.2020"; placeholderText: "дд.мм.гггг" }
            Label { text: "По:"; color: "#2c3e50" }
            TextField { id: toField; text: Qt.formatDate(new Date(), "dd.MM.yyyy"); placeholderText: "дд.мм.гггг" }
            Button { text: "Сформировать"; highlighted: true; onClicked: root.refresh() }
        }

        GridLayout {
            columns: 3
            columnSpacing: 16
            rowSpacing: 16

            Repeater {
                model: [
                    { label: "Доход за период", value: (root.summary.income || 0).toFixed(0) + " ₽", color: "#27ae60" },
                    { label: "Всего техники", value: root.summary.totalEquipment || 0, color: "#3498db" },
                    { label: "Сейчас в аренде", value: root.summary.rentedNow || 0, color: "#e67e22" }
                ]
                delegate: Rectangle {
                    Layout.preferredWidth: 220
                    Layout.preferredHeight: 90
                    radius: 8
                    color: "white"
                    border.color: modelData.color
                    ColumnLayout {
                        anchors.centerIn: parent
                        Label { text: modelData.value; font.pixelSize: 24; font.bold: true; color: modelData.color }
                        Label { text: modelData.label; color: "#666" }
                    }
                }
            }
        }

        Label { text: "Загруженность инвентаря"; font.bold: true; color: "#2c3e50" }

        // Заголовки колонок
        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            Label { text: "Название"; font.bold: true; Layout.preferredWidth: 220; color: "#2c3e50" }
            Label { text: "Тип"; font.bold: true; Layout.preferredWidth: 140; color: "#2c3e50" }
            Label { text: "Аренд"; font.bold: true; Layout.preferredWidth: 100; color: "#2c3e50" }
            Item { Layout.fillWidth: true }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            ColumnLayout {
                width: parent.width
                spacing: 6
                Repeater {
                    model: root.usageData
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        height: 40
                        radius: 4
                        color: "white"
                        border.color: "#eee"

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 8

                            Label {
                                text: modelData.name !== "" ? modelData.name : modelData.id
                                Layout.preferredWidth: 220
                                color: "#2c3e50"
                                elide: Text.ElideRight
                            }
                            Label {
                                text: modelData.type
                                color: "#888"
                                Layout.preferredWidth: 140
                            }
                            Label {
                                text: "Аренд: " + Number(modelData.rentalsCount || 0).toFixed(0)
                                font.bold: true
                                Layout.preferredWidth: 100
                                color: "#2c3e50"
                            }
                            Item { Layout.fillWidth: true }
                        }
                    }
                }
            }
        }
    }
}
