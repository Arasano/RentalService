import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property var eqData: []

    function refresh() { eqData = app.filterEquipment("", "") }
    Component.onCompleted: refresh()
    Connections {
        target: app
        function onEquipmentChanged() { root.refresh() }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            Label { text: "Инвентарь"; font.pixelSize: 22; font.bold: true; color: "#2c3e50" }
            Item { Layout.fillWidth: true }
            Button { text: "Добавить"; highlighted: true; onClicked: addDialog.open() }
            Button {
                text: "Экспорт"
                onClicked: {
                    var ok = app.exportEquipment("/tmp/equipment_export.json")
                    toastLabel.text = ok ? "Экспортировано в /tmp/equipment_export.json" : "Ошибка экспорта"
                    toastTimer.restart()
                }
            }
            Button {
                text: "Импорт"
                onClicked: {
                    var ok = app.importEquipment("/tmp/equipment_export.json")
                    toastLabel.text = ok ? "Импортировано" : "Файл не найден"
                    toastTimer.restart()
                    root.refresh()
                }
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            GridView {
                anchors.fill: parent
                cellWidth: 260
                cellHeight: 180
                model: root.eqData
                delegate: EquipmentCard {
                    width: 250
                    height: 170
                    eqId: modelData.id
                    eqName: modelData.name
                    eqType: modelData.type
                    eqStatus: modelData.status
                    eqPrice: modelData.price
                    eqDescription: modelData.description || ""
                    isAdminView: true
                    onRemoveClicked: app.removeEquipment(modelData.id)
                }
            }
        }
    }

    Rectangle {
        id: toast
        visible: toastLabel.text !== ""
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.margins: 20
        color: "#2c3e50"
        radius: 6
        width: toastLabel.width + 24
        height: toastLabel.height + 12
        Label {
            id: toastLabel
            anchors.centerIn: parent
            text: ""
            color: "white"
        }
        Timer {
            id: toastTimer
            interval: 3000
            onTriggered: toastLabel.text = ""
        }
    }
    Dialog {
        id: addDialog
        title: "Новая единица техники"
        modal: true
        anchors.centerIn: Overlay.overlay
        width: 380

        background: Rectangle {
            color: "#ffffff"
            radius: 8
            border.color: "#34495e"
            border.width: 1
        }

        header: Label {
            text: "Новая единица техники"
            font.bold: true
            font.pixelSize: 18
            color: "#2c3e50"
            padding: 16
        }

        contentItem: ColumnLayout {
            spacing: 14

            ColumnLayout {
                spacing: 4
                Label { text: "Название"; font.bold: true; color: "#2c3e50" }
                TextField {
                    id: nameField
                    placeholderText: "Например: Перфоратор Bosch"
                    Layout.fillWidth: true
                    color: "#2c3e50"
                    placeholderTextColor: "#95a5a6"
                    background: Rectangle {
                        color: "#f5f5f7"
                        radius: 4
                        border.color: "#bdc3c7"
                        border.width: 1
                    }
                }
            }

            ColumnLayout {
                spacing: 4
                Label { text: "Тип техники"; font.bold: true; color: "#2c3e50" }
                TextField {
                    id: typeField
                    placeholderText: "дрель, генератор, сварка..."
                    Layout.fillWidth: true
                    color: "#2c3e50"
                    placeholderTextColor: "#95a5a6"
                    background: Rectangle {
                        color: "#f5f5f7"
                        radius: 4
                        border.color: "#bdc3c7"
                        border.width: 1
                    }
                }
            }

            ColumnLayout {
                spacing: 4
                Label { text: "Цена в сутки, ₽"; font.bold: true; color: "#2c3e50" }
                TextField {
                    id: priceField
                    placeholderText: "500"
                    validator: DoubleValidator { bottom: 0; decimals: 0 }
                    Layout.fillWidth: true
                    color: "#2c3e50"
                    placeholderTextColor: "#95a5a6"
                    background: Rectangle {
                        color: "#f5f5f7"
                        radius: 4
                        border.color: "#bdc3c7"
                        border.width: 1
                    }
                }
            }

            ColumnLayout {
                spacing: 4
                Label { text: "Описание"; font.bold: true; color: "#2c3e50" }
                TextField {
                    id: descField
                    placeholderText: "Мощный перфоратор 800Вт"
                    Layout.fillWidth: true
                    color: "#2c3e50"
                    placeholderTextColor: "#95a5a6"
                    background: Rectangle {
                        color: "#f5f5f7"
                        radius: 4
                        border.color: "#bdc3c7"
                        border.width: 1
                    }
                }
            }

            RowLayout {
                Layout.alignment: Qt.AlignRight
                Layout.topMargin: 8
                spacing: 12

                Button {
                    text: "Отмена"
                    onClicked: addDialog.close()
                }
                Button {
                    text: "Добавить"
                    highlighted: true
                    onClicked: {
                        if (nameField.text.trim() === "" || typeField.text.trim() === "") {
                            console.log("[DIALOG] Название и тип обязательны")
                            return
                        }
                        app.addEquipment(nameField.text, typeField.text,
                                         parseFloat(priceField.text) || 0, descField.text)
                        nameField.text = ""
                        typeField.text = ""
                        priceField.text = ""
                        descField.text = ""
                        addDialog.close()
                    }
                }
            }
        }
    }
}
