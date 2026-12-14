import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    property var rentalData: []

    function refresh() { rentalData = app.getClientRentals() }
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
        spacing: 16

        Label { text: "Мои аренды"; font.pixelSize: 22; font.bold: true; color: "#2c3e50" }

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
                        eqType: modelData.equipmentType
                        period: modelData.start + " — " + modelData.end
                        days: modelData.days
                        deposit: modelData.deposit
                        total: modelData.total
                        status: modelData.status
                        showActions: false
                    }
                }
            }
        }

        Label {
            visible: root.rentalData.length === 0
            text: "У вас пока нет аренд. Перейдите в каталог."
            color: "#888"
        }
    }
}
