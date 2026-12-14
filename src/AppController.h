#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QDate>
#include "User.h"
#include "Equipment.h"
#include "Rental.h"
#include "Rate.h"
#include "EquipmentModel.h"
#include "RentalModel.h"
#include "RateModel.h"
#include "ReportManager.h"
#include "StorageManager.h"
#include "PricingStrategy.h"

class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(EquipmentModel* equipmentModel READ equipmentModel CONSTANT)
    Q_PROPERTY(RentalModel* rentalModel READ rentalModel CONSTANT)
    Q_PROPERTY(RateModel* rateModel READ rateModel CONSTANT)
    Q_PROPERTY(QString currentUser READ currentUser NOTIFY currentUserChanged)
    Q_PROPERTY(bool isAdmin READ isAdmin NOTIFY currentUserChanged)

public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController();

    EquipmentModel* equipmentModel() const { return m_equipmentModel; }
    RentalModel* rentalModel() const { return m_rentalModel; }
    RateModel* rateModel() const { return m_rateModel; }
    QString currentUser() const { return m_currentUser ? m_currentUser->login() : ""; }
    bool isAdmin() const { return m_currentUser ? m_currentUser->isAdmin() : false; }

    Q_INVOKABLE bool login(const QString &login, const QString &password);
    Q_INVOKABLE bool registerUser(const QString &login, const QString &password,
                                  const QString &fullName, const QString &phone);
    Q_INVOKABLE void logout();

    // Equipment
    Q_INVOKABLE bool addEquipment(const QString &name, const QString &type,
                                  double pricePerDay, const QString &description);
    Q_INVOKABLE bool removeEquipment(const QString &id);
    Q_INVOKABLE QVariantList getEquipmentTypes();
    Q_INVOKABLE QVariantList filterEquipment(const QString &type, const QString &status);
    Q_INVOKABLE QVariantList searchEquipment(const QString &query);

    // Rental
    Q_INVOKABLE bool createRental(const QString &equipmentId,
                                  const QString &startDateStr, const QString &endDateStr,
                                  double deposit, const QString &strategyName);
    Q_INVOKABLE bool completeRental(const QString &rentalId);
    Q_INVOKABLE bool cancelRental(const QString &rentalId);
    Q_INVOKABLE QVariantList getClientRentals();
    Q_INVOKABLE QVariantList getAllRentals();
    Q_INVOKABLE QVariantList searchRentals(const QString &query, const QString &field);

    // Rate
    Q_INVOKABLE bool addRate(const QString &type, double price, double weekly, double seasonal);
    Q_INVOKABLE bool updateRate(const QString &type, double price, double weekly, double seasonal);

    // Pricing (Strategy)
    Q_INVOKABLE double calculatePrice(const QString &equipmentId, int days, const QString &strategyName);
    Q_INVOKABLE QVariantList getAvailableStrategies();

    // Reports
    Q_INVOKABLE double getIncome(const QString &from, const QString &to);
    Q_INVOKABLE QVariantList getEquipmentUsage(const QString &from, const QString &to);
    Q_INVOKABLE QVariantMap getSummary(const QString &from, const QString &to);

    // Import/Export
    Q_INVOKABLE bool exportEquipment(const QString &filePath);
    Q_INVOKABLE bool importEquipment(const QString &filePath);

    Q_INVOKABLE QVariantList getAllRates();

signals:
    void currentUserChanged();
    void equipmentChanged();
    void rentalCreated(const QString &rentalId);
    void rentalCompleted(const QString &rentalId);
    void rentalCancelled(const QString &rentalId);

private:
    void loadAllData();
    void saveAllData();
    void initDefaultData();
    PricingStrategy* createStrategy(const QString &name);
    void notifyEquipmentStatusChanged(const QString &equipmentId, const QString &newStatus);

    QList<User*> m_users;
    QList<Equipment*> m_equipment;
    QList<Rental*> m_rentals;
    QList<Rate*> m_rates;
    User *m_currentUser = nullptr;

    EquipmentModel *m_equipmentModel;
    RentalModel *m_rentalModel;
    RateModel *m_rateModel;
    ReportManager *m_reportManager;
    StorageManager *m_storage;
};

#endif // APPCONTROLLER_H
