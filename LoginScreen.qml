import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    signal loginSuccess()

    Rectangle {
        anchors.fill: parent
        color: "#ffffff"

        ColumnLayout {
            anchors.centerIn: parent
            spacing: 16
            width: 360

            Label {
                text: "Сервис аренды техники"
                font.pixelSize: 26
                font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }

            TabBar {
                id: tabBar
                Layout.fillWidth: true
                TabButton { text: "Вход" }
                TabButton { text: "Регистрация" }
            }

            StackLayout {
                Layout.fillWidth: true
                currentIndex: tabBar.currentIndex

                // === ВХОД ===
                ColumnLayout {
                    spacing: 12
                    TextField {
                        id: loginField
                        placeholderText: "Логин"
                        Layout.fillWidth: true
                        text: "client1"
                    }
                    TextField {
                        id: passwordField
                        placeholderText: "Пароль"
                        echoMode: TextInput.Password
                        Layout.fillWidth: true
                        text: "123"
                    }
                    Label {
                        id: loginError
                        color: "red"
                        visible: text !== ""
                    }
                    Button {
                        text: "Войти"
                        Layout.fillWidth: true
                        highlighted: true
                        onClicked: {
                            if (app.login(loginField.text, passwordField.text)) {
                                loginSuccess()
                            } else {
                                loginError.text = "Неверный логин или пароль"
                            }
                        }
                    }
                    Label {
                        text: "Тестовые аккаунты:\n• admin / admin (администратор)\n• client1 / 123 (клиент)"
                        font.pixelSize: 11
                        color: "#666"
                    }
                }

                // === РЕГИСТРАЦИЯ ===
                ColumnLayout {
                    spacing: 12
                    TextField { id: regLogin; placeholderText: "Логин"; Layout.fillWidth: true }
                    TextField { id: regPass; placeholderText: "Пароль"; echoMode: TextInput.Password; Layout.fillWidth: true }
                    TextField { id: regName; placeholderText: "ФИО"; Layout.fillWidth: true }
                    TextField { id: regPhone; placeholderText: "Телефон"; Layout.fillWidth: true }
                    Label { id: regError; color: "red"; visible: text !== "" }
                    Button {
                        text: "Зарегистрироваться"
                        Layout.fillWidth: true
                        onClicked: {
                            if (regLogin.text === "" || regPass.text === "") {
                                regError.text = "Заполните логин и пароль"
                                return
                            }
                            if (app.registerUser(regLogin.text, regPass.text, regName.text, regPhone.text)) {
                                loginField.text = regLogin.text
                                passwordField.text = regPass.text
                                tabBar.currentIndex = 0
                            } else {
                                regError.text = "Логин уже занят"
                            }
                        }
                    }
                }
            }
        }
    }
}
