import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property bool isAdminView: false
    property var catalogData: []

    function refresh() {
        var type = typeFilter.currentIndex === 0 ? "" : typeFilter.currentText
        var status = statusFilter.currentIndex === 0 ? "" : statusFilter.currentText
        var query = searchField.text.trim()

        if (query.length > 0) {
            var found = app.searchEquipment(query)
            if (type !== "" || status !== "") {
                found = found.filter(function(item) {
                    return (type === "" || item.type === type) &&
                           (status === "" || item.status === status)
                })
            }
            catalogData = found
        } else {
            catalogData = app.filterEquipment(type, status)
        }
    }

    Component.onCompleted: refresh()
    Connections {
        target: app
        function onEquipmentChanged() {
            console.log("[CATALOG] equipmentChanged signal received")
            root.refresh()
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Label { text: "Каталог техники"; font.pixelSize: 22; font.bold: true; color: "#2c3e50" }

        RowLayout {
            spacing: 12
            Layout.fillWidth: true

            TextField {
                id: searchField
                placeholderText: "Поиск по названию..."
                Layout.fillWidth: true
                onTextChanged: root.refresh()
            }
            ComboBox {
                id: typeFilter
                model: ["Все типы"].concat(app.getEquipmentTypes())
                onActivated: root.refresh()
            }
            ComboBox {
                id: statusFilter
                model: ["Любой статус", "свободен", "в аренде"]
                onActivated: root.refresh()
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
                model: root.catalogData
                delegate: EquipmentCard {
                    width: 250
                    height: 170
                    eqId: modelData.id
                    eqName: modelData.name
                    eqType: modelData.type
                    eqStatus: modelData.status
                    eqPrice: modelData.price
                    eqDescription: modelData.description || ""
                    isAdminView: false
                    onRentClicked: rentalDialog.openFor(modelData.id, modelData.name, modelData.price)
                }
            }
        }

        Label {
            visible: root.catalogData.length === 0
            text: "Ничего не найдено"
            color: "#888"
        }
    }

    RentalForm { id: rentalDialog }
}
