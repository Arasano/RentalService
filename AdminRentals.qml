import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property var rentalData: []

    function refresh() { rentalData = app.getAllRentals() }
    Component.onCompleted: refresh()
    Connections {
        target: app
        function onRentalCreated() { root.refresh() }
        function onRentalCompleted() { root.refresh() }
        function onRentalCancelled() { root.refresh() }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 12

        Label { text: "Все аренды"; font.pixelSize: 22; font.bold: true; color: "#2c3e50" }

        RowLayout {
            Layout.fillWidth: true
            TextField {
                id: searchField
                placeholderText: "Поиск по клиенту..."
                Layout.fillWidth: true
                onTextChanged: {
                    if (text === "") root.refresh()
                    else root.rentalData = app.searchRentals(text, "client")
                }
            }
            TextField {
                id: dateField
                placeholderText: "Поиск по дате (дд.мм)"
                Layout.preferredWidth: 180
                onTextChanged: {
                    if (text === "") root.refresh()
                    else root.rentalData = app.searchRentals(text, "date")
                }
            }
            ComboBox {
                id: statusCombo
                model: ["Все статусы", "активна", "завершена", "отменена"]
                onActivated: {
                    if (currentIndex === 0) root.refresh()
                    else root.rentalData = app.searchRentals(currentText, "status")
                }
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            ColumnLayout {
                width: parent.width
                spacing: 8
                Repeater {
                    model: root.rentalData
                    delegate: RentalRow {
                        Layout.fillWidth: true
                        rentalId: modelData.id
                        eqName: modelData.equipmentName
                        client: modelData.client
                        period: modelData.start + " — " + modelData.end
                        days: modelData.days
                        deposit: modelData.deposit
                        total: modelData.total
                        status: modelData.status
                        showActions: modelData.status === "активна"
                        onCompleteClicked: app.completeRental(modelData.id)
                        onCancelClicked: app.cancelRental(modelData.id)
                    }
                }
            }
        }
    }
}
