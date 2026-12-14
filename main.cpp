#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QVariant>
#include "src/AppController.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName("SibGUTI");
    app.setApplicationName("RentalService");

    AppController controller;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("app", QVariant::fromValue<QObject*>(&controller));
    engine.loadFromModule("RentalService", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
