#include "StorageManager.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QStandardPaths>

StorageManager::StorageManager(QObject *parent) : QObject(parent) {
    QDir dir(dataDir());
    if (!dir.exists()) dir.mkpath(".");
}

QString StorageManager::dataDir() const {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/RentalService";
}

void StorageManager::setEquipmentSource(const QList<Equipment*> &eq) {
    m_equipmentSource = eq;
}

// === USERS ===
void StorageManager::saveUsers(const QList<User*> &users) {
    QJsonArray arr;
    for (User *u : users) {
        QJsonObject o;
        o["login"] = u->login();
        o["password"] = u->password();
        o["fullName"] = u->fullName();
        o["phone"] = u->phone();
        o["isAdmin"] = u->isAdmin();
        arr.append(o);
    }
    QFile f(dataDir() + "/users.json");
    f.open(QIODevice::WriteOnly);
    f.write(QJsonDocument(arr).toJson());
}

QList<User*> StorageManager::loadUsers() {
    QList<User*> result;
    QFile f(dataDir() + "/users.json");
    if (!f.open(QIODevice::ReadOnly)) return result;
    QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
    for (const QJsonValue &v : arr) {
        QJsonObject o = v.toObject();
        User *u = new User(o["login"].toString(), o["password"].toString(),
                           o["fullName"].toString(), o["phone"].toString(),
                           o["isAdmin"].toBool());
        result.append(u);
    }
    return result;
}

// === EQUIPMENT ===
void StorageManager::saveEquipment(const QList<Equipment*> &equipment) {
    QJsonArray arr;
    for (Equipment *e : equipment) {
        QJsonObject o;
        o["id"] = e->id();
        o["name"] = e->name();
        o["type"] = e->type();
        o["status"] = e->status();
        o["pricePerDay"] = e->pricePerDay();
        o["description"] = e->description();
        arr.append(o);
    }
    QFile f(dataDir() + "/equipment.json");
    f.open(QIODevice::WriteOnly);
    f.write(QJsonDocument(arr).toJson());
}

QList<Equipment*> StorageManager::loadEquipment() {
    QList<Equipment*> result;
    QFile f(dataDir() + "/equipment.json");
    if (!f.open(QIODevice::ReadOnly)) return result;
    QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
    for (const QJsonValue &v : arr) {
        QJsonObject o = v.toObject();
        Equipment *e = new Equipment(o["id"].toString(), o["name"].toString(),
                                     o["type"].toString(), o["status"].toString(),
                                     o["pricePerDay"].toDouble(), o["description"].toString());
        result.append(e);
    }
    return result;
}

// === RENTALS ===
void StorageManager::saveRentals(const QList<Rental*> &rentals) {
    QJsonArray arr;
    for (Rental *r : rentals) {
        QJsonObject o;
        o["id"] = r->id();
        o["equipmentId"] = r->equipmentId();
        o["clientLogin"] = r->clientLogin();
        o["startDate"] = r->startDate().toString(Qt::ISODate);
        o["endDate"] = r->endDate().toString(Qt::ISODate);
        o["deposit"] = r->deposit();
        o["totalPrice"] = r->totalPrice();
        o["status"] = r->status();
        arr.append(o);
    }
    QFile f(dataDir() + "/rentals.json");
    f.open(QIODevice::WriteOnly);
    f.write(QJsonDocument(arr).toJson());
}

QList<Rental*> StorageManager::loadRentals() {
    QList<Rental*> result;
    QFile f(dataDir() + "/rentals.json");
    if (!f.open(QIODevice::ReadOnly)) return result;
    QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
    for (const QJsonValue &v : arr) {
        QJsonObject o = v.toObject();
        Rental *r = new Rental(o["id"].toString(), o["equipmentId"].toString(),
                               o["clientLogin"].toString(),
                               QDate::fromString(o["startDate"].toString(), Qt::ISODate),
                               QDate::fromString(o["endDate"].toString(), Qt::ISODate),
                               o["deposit"].toDouble(), o["totalPrice"].toDouble(),
                               o["status"].toString());
        result.append(r);
    }
    return result;
}

// === RATES ===
void StorageManager::saveRates(const QList<Rate*> &rates) {
    QJsonArray arr;
    for (Rate *r : rates) {
        QJsonObject o;
        o["equipmentType"] = r->equipmentType();
        o["pricePerDay"] = r->pricePerDay();
        o["weeklyDiscount"] = r->weeklyDiscount();
        o["seasonalDiscount"] = r->seasonalDiscount();
        arr.append(o);
    }
    QFile f(dataDir() + "/rates.json");
    f.open(QIODevice::WriteOnly);
    f.write(QJsonDocument(arr).toJson());
}

QList<Rate*> StorageManager::loadRates() {
    QList<Rate*> result;
    QFile f(dataDir() + "/rates.json");
    if (!f.open(QIODevice::ReadOnly)) return result;
    QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
    for (const QJsonValue &v : arr) {
        QJsonObject o = v.toObject();
        Rate *r = new Rate(o["equipmentType"].toString(), o["pricePerDay"].toDouble(),
                           o["weeklyDiscount"].toDouble(), o["seasonalDiscount"].toDouble());
        result.append(r);
    }
    return result;
}

// === IMPORT/EXPORT ===
bool StorageManager::exportEquipment(const QString &filePath) {
    QJsonArray arr;
    for (Equipment *e : m_equipmentSource) {
        QJsonObject o;
        o["id"] = e->id();
        o["name"] = e->name();
        o["type"] = e->type();
        o["status"] = e->status();
        o["pricePerDay"] = e->pricePerDay();
        o["description"] = e->description();
        arr.append(o);
    }
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly)) return false;
    f.write(QJsonDocument(arr).toJson());
    return true;
}

bool StorageManager::importEquipment(const QString &filePath) {
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) return false;
    QJsonArray arr = QJsonDocument::fromJson(f.readAll()).array();
    // Возвращаем массив через сигнал — обрабатывается в AppController
    // Для простоты: сохраняем в equipment.json и перезагружаем
    QFile out(dataDir() + "/equipment.json");
    out.open(QIODevice::WriteOnly);
    out.write(QJsonDocument(arr).toJson());
    return true;
}
