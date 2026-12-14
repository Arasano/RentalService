import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: card
    property string eqId
    property string eqName
    property string eqType
    property string eqStatus
    property real eqPrice
    property string eqDescription
    property bool isAdminView: false

    signal rentClicked()
    signal removeClicked()

    radius: 8
    color: "white"
    border.color: eqStatus === "в аренде" ? "#e74c3c" : "#27ae60"
    border.width: 2

    Behavior on border.color {
        ColorAnimation { duration: 300 }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 4

        RowLayout {
            Layout.fillWidth: true
            Label {
                text: eqName
                font.bold: true
                font.pixelSize: 15
                elide: Text.ElideRight
                Layout.fillWidth: true
                color: "#2c3e50"
            }
            Rectangle {
                width: statusText.width + 12
                height: statusText.height + 6
                radius: 8
                color: eqStatus === "в аренде" ? "#fdecea" : "#eafaf1"
                Label {
                    id: statusText
                    anchors.centerIn: parent
                    text: eqStatus
                    color: eqStatus === "в аренде" ? "#c0392b" : "#27ae60"
                    font.pixelSize: 11
                }
            }
        }

        Label { text: "Тип: " + eqType; color: "#666"; font.pixelSize: 12 }
        Label { text: "Цена: " + eqPrice.toFixed(0) + " ₽/сут"; font.bold: true; color: "#2980b9" }
        Label { text: eqDescription; color: "#888"; font.pixelSize: 11; elide: Text.ElideRight; Layout.fillWidth: true }

        Item { Layout.fillHeight: true }

        RowLayout {
            Button {
                text: "Арендовать"
                highlighted: true
                enabled: eqStatus === "свободен"
                onClicked: card.rentClicked()
            }
            Item { Layout.fillWidth: true }
            Button {
                text: "Удалить"
                flat: true
                visible: card.isAdminView
                contentItem: Label { text: parent.text; color: "#e74c3c" }
                onClicked: card.removeClicked()
            }
        }
    }
}
