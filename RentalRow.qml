import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: row
    height: 70
    radius: 6
    color: "white"
    border.color: "#ddd"

    property string rentalId
    property string eqName
    property string eqType
    property string client
    property string period
    property int days
    property real deposit
    property real total
    property string status
    property bool showActions: true

    signal completeClicked()
    signal cancelClicked()

    function statusColor() {
        if (status === "активна") return "#3498db"
        if (status === "завершена") return "#27ae60"
        return "#95a5a6"
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 12

        ColumnLayout {
            Layout.preferredWidth: 200
            Label {
                text: eqName !== "" ? eqName : ("Техника " + rentalId)
                font.bold: true
                elide: Text.ElideRight
                Layout.fillWidth: true
                color: "#2c3e50"
            }
            Label {
                text: client ? "Клиент: " + client : ""
                color: "#888"
                font.pixelSize: 11
                visible: text !== ""
            }
        }
        ColumnLayout {
            Layout.preferredWidth: 160
            Label { text: period; font.pixelSize: 12 }
            Label { text: days + " дн."; color: "#888"; font.pixelSize: 11 }
        }
        Label { text: "Залог: " + deposit.toFixed(0) + " ₽"; Layout.preferredWidth: 110; font.pixelSize: 12 }
        Label { text: "Итого: " + total.toFixed(0) + " ₽"; font.bold: true; color: "#2980b9"; Layout.preferredWidth: 110 }

        Rectangle {
            Layout.preferredWidth: 90
            height: 24
            radius: 12
            color: row.statusColor()
            Label { anchors.centerIn: parent; text: row.status; color: "white"; font.pixelSize: 11 }
        }

        Item { Layout.fillWidth: true }

        RowLayout {
            visible: row.showActions
            Button { text: "Завершить"; highlighted: true; onClicked: row.completeClicked() }
            Button { text: "Отменить"; flat: true; onClicked: row.cancelClicked() }
        }
    }
}
