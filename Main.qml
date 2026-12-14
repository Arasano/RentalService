import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    visible: true
    width: 1100
    height: 720
    title: "Сервис аренды техники"
    color: "#f5f5f7"

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: loginScreen
    }

    Component {
        id: loginScreen
        LoginScreen {
            onLoginSuccess: {
                if (app.isAdmin)
                    stack.replace(adminDashboard)
                else
                    stack.replace(clientDashboard)
            }
        }
    }

    Component {
        id: clientDashboard
        ClientDashboard {
            onLogout: { app.logout(); stack.replace(loginScreen) }
        }
    }

    Component {
        id: adminDashboard
        AdminDashboard {
            onLogout: { app.logout(); stack.replace(loginScreen) }
        }
    }
}
