#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include <QObject>
#include <QString>
#include <QJsonArray>
#include <QJsonObject>
#include "User.h"
#include "Equipment.h"
#include "Rental.h"
#include "Rate.h"

class StorageManager : public QObject
{
    Q_OBJECT
public:
    explicit StorageManager(QObject *parent = nullptr);

    void saveUsers(const QList<User*> &users);
    QList<User*> loadUsers();

    void saveEquipment(const QList<Equipment*> &equipment);
    QList<Equipment*> loadEquipment();

    void saveRentals(const QList<Rental*> &rentals);
    QList<Rental*> loadRentals();

    void saveRates(const QList<Rate*> &rates);
    QList<Rate*> loadRates();

    // Импорт/экспорт оборудования
    Q_INVOKABLE bool exportEquipment(const QString &filePath);
    Q_INVOKABLE bool importEquipment(const QString &filePath);

    void setEquipmentSource(const QList<Equipment*> &eq);

private:
    QString dataDir() const;
    QList<Equipment*> m_equipmentSource;
};

#endif // STORAGEMANAGER_H
