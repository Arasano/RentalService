import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property var ratesData: []

    function refresh() { ratesData = app.getAllRates() }
    Component.onCompleted: refresh()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 12

        Label { text: "Тарифы по типам техники"; font.pixelSize: 22; font.bold: true; color: "#2c3e50" }

        RowLayout {
            Layout.fillWidth: true
            TextField { id: newType; placeholderText: "Тип техники"; Layout.fillWidth: true }
            TextField { id: newPrice; placeholderText: "Цена/сутки"; Layout.preferredWidth: 120 }
            TextField { id: newWeek; placeholderText: "Скидка нед. (0-1)"; Layout.preferredWidth: 140 }
            TextField { id: newSeason; placeholderText: "Сезонная (0-1)"; Layout.preferredWidth: 140 }
            Button {
                text: "Добавить"
                highlighted: true
                onClicked: {
                    app.addRate(newType.text, parseFloat(newPrice.text) || 0,
                                parseFloat(newWeek.text) || 0, parseFloat(newSeason.text) || 0)
                    newType.text = ""; newPrice.text = ""; newWeek.text = ""; newSeason.text = ""
                    root.refresh()
                }
            }
        }

        // Заголовки колонок
        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            Label { text: "Тип"; font.bold: true; Layout.preferredWidth: 160; color: "#2c3e50" }
            Label { text: "Цена/сутки"; font.bold: true; Layout.preferredWidth: 120; color: "#2c3e50" }
            Label { text: "Скидка нед."; font.bold: true; Layout.preferredWidth: 120; color: "#2c3e50" }
            Label { text: "Сезонная"; font.bold: true; Layout.preferredWidth: 120; color: "#2c3e50" }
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
                    model: root.ratesData
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        height: 50
                        radius: 6
                        color: "white"
                        border.color: "#ddd"

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 8

                            Label {
                                text: modelData.type
                                font.bold: true
                                Layout.preferredWidth: 160
                                color: "#2c3e50"
                            }
                            Label {
                                text: modelData.price.toFixed(0) + " ₽"
                                Layout.preferredWidth: 120
                            }
                            Label {
                                text: (modelData.weekly * 100).toFixed(0) + "%"
                                Layout.preferredWidth: 120
                            }
                            Label {
                                text: (modelData.seasonal * 100).toFixed(0) + "%"
                                Layout.preferredWidth: 120
                            }
                            Item { Layout.fillWidth: true }
                        }
                    }
                }
            }
        }
    }
}
