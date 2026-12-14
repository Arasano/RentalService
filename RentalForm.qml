import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dlg
    modal: true
    title: "Оформление аренды"
    anchors.centerIn: Overlay.overlay
    width: 420

    property string eqId: ""
    property string eqName: ""
    property real eqPrice: 0

    function openFor(id, name, price) {
        dlg.eqId = id
        dlg.eqName = name
        dlg.eqPrice = price
        startField.text = Qt.formatDate(new Date(), "dd.MM.yyyy")
        endField.text = Qt.formatDate(new Date(Date.now() + 86400000), "dd.MM.yyyy")
        depositField.text = "2000"
        recalc()
        dlg.open()
    }

    function recalc() {
        var startParts = startField.text.split(".")
        var endParts = endField.text.split(".")

        // Проверка формата ДД.ММ.ГГГГ
        if (startParts.length !== 3 || endParts.length !== 3) {
            totalLabel.text = "Введите даты в формате ДД.ММ.ГГГГ"
            totalLabel.color = "red"
            return
        }

        var start = new Date(startParts[2], startParts[1] - 1, startParts[0])
        var end = new Date(endParts[2], endParts[1] - 1, endParts[0])

        if (isNaN(start.getTime()) || isNaN(end.getTime())) {
            totalLabel.text = "Некорректная дата"
            totalLabel.color = "red"
            return
        }

        if (end < start) {
            totalLabel.text = "Дата окончания раньше даты начала"
            totalLabel.color = "red"
            return
        }

        var days = Math.round((end - start) / 86400000) + 1
        var price = app.calculatePrice(dlg.eqId, days, strategyCombo.currentText)
        totalLabel.text = "Срок: " + days + " дн.  Итого: " + price.toFixed(0) + " ₽"
        totalLabel.color = "#2980b9"
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Label { text: "Техника: " + dlg.eqName; font.bold: true }
        Label { text: "Цена в сутки: " + dlg.eqPrice.toFixed(0) + " ₽" }

        RowLayout {
            Label { text: "С:"; Layout.preferredWidth: 90 }
            TextField { id: startField; Layout.fillWidth: true; placeholderText: "дд.мм.гггг"; onTextChanged: dlg.recalc() }
        }
        RowLayout {
            Label { text: "По:"; Layout.preferredWidth: 90 }
            TextField { id: endField; Layout.fillWidth: true; placeholderText: "дд.мм.гггг"; onTextChanged: dlg.recalc() }
        }
        RowLayout {
            Label { text: "Залог, ₽:"; Layout.preferredWidth: 90 }
            TextField { id: depositField; Layout.fillWidth: true; validator: IntValidator { bottom: 0 } }
        }
        RowLayout {
            Label { text: "Тариф:"; Layout.preferredWidth: 90 }
            ComboBox {
                id: strategyCombo
                Layout.fillWidth: true
                model: app.getAvailableStrategies()
                onActivated: dlg.recalc()
            }
        }

        Label { id: totalLabel; font.bold: true; color: "#2980b9" }
        Label { id: errorLabel; color: "red"; visible: text !== "" }

        RowLayout {
            Layout.alignment: Qt.AlignRight
            Button {
                text: "Отмена"
                onClicked: dlg.close()
            }
            Button {
                text: "Оформить"
                highlighted: true
                onClicked: {
                    var ok = app.createRental(dlg.eqId, startField.text, endField.text,
                                              parseFloat(depositField.text) || 0,
                                              strategyCombo.currentText)
                    if (ok) {
                        errorLabel.text = ""
                        dlg.close()
                    } else {
                        errorLabel.text = "Ошибка оформления (техника занята или даты неверны)"
                    }
                }
            }
        }
    }
}
