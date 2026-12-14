#include "AppController.h"
#include <QUuid>
#include <QDateTime>
#include <QSet>
#include <QDebug>

AppController::AppController(QObject *parent) : QObject(parent) {
    m_equipmentModel = new EquipmentModel(this);
    m_rentalModel = new RentalModel(this);
    m_rateModel = new RateModel(this);
    m_reportManager = new ReportManager(this);
    m_storage = new StorageManager(this);
    loadAllData();
}

AppController::~AppController() {
    saveAllData();
    qDeleteAll(m_users);
    qDeleteAll(m_equipment);
    qDeleteAll(m_rentals);
    qDeleteAll(m_rates);
}

void AppController::loadAllData() {
    m_users = m_storage->loadUsers();
    m_equipment = m_storage->loadEquipment();
    m_rentals = m_storage->loadRentals();
    m_rates = m_storage->loadRates();

    if (m_users.isEmpty() || m_equipment.isEmpty() || m_rates.isEmpty()) {
        initDefaultData();
    }

    for (Equipment *e : m_equipment) m_equipmentModel->addEquipment(e);
    for (Rental *r : m_rentals) m_rentalModel->addRental(r);
    for (Rate *r : m_rates) m_rateModel->addRate(r);

    m_reportManager->setData(m_rentals, m_equipment);
    m_storage->setEquipmentSource(m_equipment);
}

void AppController::saveAllData() {
    m_storage->saveUsers(m_users);
    m_storage->saveEquipment(m_equipment);
    m_storage->saveRentals(m_rentals);
    m_storage->saveRates(m_rates);
}

void AppController::initDefaultData() {
    if (m_users.isEmpty()) {
        m_users.append(new User("admin", "admin", "Администратор", "+70000000000", true));
        m_users.append(new User("client1", "123", "Иван Иванов", "+79001112233", false));
    }
    if (m_equipment.isEmpty()) {
        m_equipment.append(new Equipment("EQ1", "Перфоратор Bosch", "дрель", "свободен", 500, "Мощный перфоратор 800Вт"));
        m_equipment.append(new Equipment("EQ2", "Генератор 3кВт", "генератор", "свободен", 1200, "Бензиновый генератор"));
        m_equipment.append(new Equipment("EQ3", "Бетономешалка", "бетономешалка", "свободен", 800, "Объём 130 л"));
        m_equipment.append(new Equipment("EQ4", "Шлифмашина", "дрель", "свободен", 400, "Угловая шлифмашина"));
        m_equipment.append(new Equipment("EQ5", "Сварочный аппарат", "сварка", "свободен", 900, "Инвертор 200А"));
        for (Equipment *e : m_equipment) e->setParent(this);
    }
    if (m_rates.isEmpty()) {
        m_rates.append(new Rate("дрель", 500, 0.1, 0.15));
        m_rates.append(new Rate("генератор", 1200, 0.1, 0.15));
        m_rates.append(new Rate("бетономешалка", 800, 0.1, 0.15));
        m_rates.append(new Rate("сварка", 900, 0.1, 0.15));
        for (Rate *r : m_rates) r->setParent(this);
    }
    saveAllData();
}

bool AppController::login(const QString &login, const QString &password) {
    for (User *u : m_users) {
        if (u->login() == login && u->password() == password) {
            m_currentUser = u;
            emit currentUserChanged();
            return true;
        }
    }
    return false;
}

bool AppController::registerUser(const QString &login, const QString &password,
                                 const QString &fullName, const QString &phone) {
    for (User *u : m_users) {
        if (u->login() == login) return false;
    }
    User *u = new User(login, password, fullName, phone, false, this);
    m_users.append(u);
    m_storage->saveUsers(m_users);
    return true;
}

void AppController::logout() {
    m_currentUser = nullptr;
    emit currentUserChanged();
}

// === Equipment ===
bool AppController::addEquipment(const QString &name, const QString &type,
                                 double pricePerDay, const QString &description) {
    QString id = "EQ" + QString::number(m_equipment.size() + 1) + "_" +
                 QString::number(QDateTime::currentMSecsSinceEpoch());
    Equipment *e = new Equipment(id, name, type, "свободен", pricePerDay, description, this);
    m_equipment.append(e);
    m_equipmentModel->addEquipment(e);
    m_storage->saveEquipment(m_equipment);
    m_storage->setEquipmentSource(m_equipment);
    emit equipmentChanged();
    return true;
}

bool AppController::removeEquipment(const QString &id) {
    for (int i = 0; i < m_equipment.size(); ++i) {
        if (m_equipment[i]->id() == id) {
            if (m_equipment[i]->status() == "в аренде") return false;
            Equipment *e = m_equipment[i];
            m_equipment.removeAt(i);
            m_equipmentModel->removeEquipment(id);
            m_storage->saveEquipment(m_equipment);
            m_storage->setEquipmentSource(m_equipment);
            e->deleteLater();
            emit equipmentChanged();
            return true;
        }
    }
    return false;
}

QVariantList AppController::getEquipmentTypes() {
    QVariantList result;
    QSet<QString> types;
    for (Equipment *e : m_equipment) types.insert(e->type());
    for (const QString &t : types) result.append(t);
    return result;
}

QVariantList AppController::filterEquipment(const QString &type, const QString &status) {
    QVariantList result;
    for (Equipment *e : m_equipment) {
        bool okType = type.isEmpty() || e->type() == type;
        bool okStatus = status.isEmpty() || e->status() == status;
        if (okType && okStatus) {
            QVariantMap m;
            m["id"] = e->id();
            m["name"] = e->name();
            m["type"] = e->type();
            m["status"] = e->status();
            m["price"] = e->pricePerDay();
            m["description"] = e->description();
            result.append(m);
        }
    }
    return result;
}

QVariantList AppController::searchEquipment(const QString &query) {
    QVariantList result;
    QString q = query.toLower();
    for (Equipment *e : m_equipment) {
        if (e->name().toLower().contains(q) || e->type().toLower().contains(q)) {
            QVariantMap m;
            m["id"] = e->id();
            m["name"] = e->name();
            m["type"] = e->type();
            m["status"] = e->status();
            m["price"] = e->pricePerDay();
            m["description"] = e->description();
            result.append(m);
        }
    }
    return result;
}

// === Rental ===
PricingStrategy* AppController::createStrategy(const QString &name) {
    if (name == "Недельная") return new WeeklyPricingStrategy(this);
    if (name == "Сезонная") return new SeasonalPricingStrategy(this);
    return new DailyPricingStrategy(this);
}

double AppController::calculatePrice(const QString &equipmentId, int days, const QString &strategyName) {
    Equipment *e = m_equipmentModel->findById(equipmentId);
    if (!e || days <= 0) return 0;
    PricingStrategy *strat = createStrategy(strategyName);
    double result = strat->calculate(e->pricePerDay(), days);
    strat->deleteLater();
    return result;
}

QVariantList AppController::getAvailableStrategies() {
    return {"По дням", "Недельная", "Сезонная"};
}

bool AppController::createRental(const QString &equipmentId,
                                 const QString &startDateStr, const QString &endDateStr,
                                 double deposit, const QString &strategyName) {
    Equipment *e = m_equipmentModel->findById(equipmentId);
    if (!e) return false;
    if (e->status() == "в аренде") return false;

    QDate start = QDate::fromString(startDateStr, "dd.MM.yyyy");
    QDate end = QDate::fromString(endDateStr, "dd.MM.yyyy");
    if (!start.isValid() || !end.isValid() || end < start) return false;

    int days = start.daysTo(end) + 1;
    PricingStrategy *strat = createStrategy(strategyName);
    double total = strat->calculate(e->pricePerDay(), days) + deposit;
    strat->deleteLater();

    QString id = "R" + QString::number(m_rentals.size() + 1) + "_" +
                 QString::number(QDateTime::currentMSecsSinceEpoch());
    Rental *r = new Rental(id, equipmentId, m_currentUser->login(),
                           start, end, deposit, total, "активна", this);
    m_rentals.append(r);
    m_rentalModel->addRental(r);

    notifyEquipmentStatusChanged(equipmentId, "в аренде");

    m_storage->saveRentals(m_rentals);
    m_reportManager->setData(m_rentals, m_equipment);
    emit rentalCreated(id);
    return true;
}

bool AppController::completeRental(const QString &rentalId) {
    qDebug() << "[COMPLETE] CALLED with rentalId=" << rentalId;

    for (Rental *r : m_rentals) {
        qDebug() << "[COMPLETE] Checking rental:" << r->id() << "status:" << r->status();

        if (r->id() == rentalId) {
            qDebug() << "[COMPLETE] Found rental, setting status to завершена";
            r->setStatus("завершена");
            m_rentalModel->updateStatus(rentalId, "завершена");

            QString eqId = r->equipmentId();
            qDebug() << "[COMPLETE] equipmentId=" << eqId;

            Equipment *e = m_equipmentModel->findById(eqId);
            qDebug() << "[COMPLETE] Found equipment:" << (e ? e->name() : "NULLPTR")
                     << "current status:" << (e ? e->status() : "N/A");

            notifyEquipmentStatusChanged(eqId, "свободен");

            m_storage->saveRentals(m_rentals);
            m_reportManager->setData(m_rentals, m_equipment);
            emit rentalCompleted(rentalId);

            qDebug() << "[COMPLETE] DONE";
            return true;
        }
    }

    qDebug() << "[COMPLETE] Rental NOT FOUND";
    return false;
}

bool AppController::cancelRental(const QString &rentalId) {
    for (Rental *r : m_rentals) {
        if (r->id() == rentalId) {
            r->setStatus("отменена");
            m_rentalModel->updateStatus(rentalId, "отменена");
            notifyEquipmentStatusChanged(r->equipmentId(), "свободен");
            m_storage->saveRentals(m_rentals);
            m_reportManager->setData(m_rentals, m_equipment);
            emit rentalCancelled(rentalId);
            return true;
        }
    }
    return false;
}

void AppController::notifyEquipmentStatusChanged(const QString &equipmentId, const QString &newStatus) {
    qDebug() << "[NOTIFY] equipmentId=" << equipmentId << "newStatus=" << newStatus;

    m_equipmentModel->updateStatus(equipmentId, newStatus);

    for (Equipment *e : m_equipment) {
        qDebug() << "[NOTIFY] Checking equipment:" << e->id() << "name:" << e->name();
        if (e->id() == equipmentId) {
            qDebug() << "[NOTIFY] Updating" << e->name() << "from" << e->status() << "to" << newStatus;
            e->setStatus(newStatus);
            break;
        }
    }

    m_storage->saveEquipment(m_equipment);
    m_storage->setEquipmentSource(m_equipment);
    emit equipmentChanged();

    qDebug() << "[NOTIFY] DONE, signal emitted";
}

QVariantList AppController::getClientRentals() {
    QVariantList result;
    if (!m_currentUser) return result;
    for (Rental *r : m_rentals) {
        if (r->clientLogin() == m_currentUser->login()) {
            QVariantMap m;
            m["id"] = r->id();
            m["equipmentId"] = r->equipmentId();
            Equipment *e = m_equipmentModel->findById(r->equipmentId());
            qDebug() << "[CLIENT RENTAL] rentalId=" << r->id()
                     << "eqId=" << r->equipmentId()
                     << "found=" << (e ? e->name() : QStringLiteral("NULLPTR"));
            m["equipmentName"] = e ? e->name() : "";
            m["equipmentType"] = e ? e->type() : "";
            m["start"] = r->startDate().toString("dd.MM.yyyy");
            m["end"] = r->endDate().toString("dd.MM.yyyy");
            m["deposit"] = r->deposit();
            m["total"] = r->totalPrice();
            m["status"] = r->status();
            m["days"] = r->daysCount();
            result.append(m);
        }
    }
    return result;
}

QVariantList AppController::getAllRentals() {
    QVariantList result;
    for (Rental *r : m_rentals) {
        QVariantMap m;
        m["id"] = r->id();
        m["equipmentId"] = r->equipmentId();
        Equipment *e = m_equipmentModel->findById(r->equipmentId());
        m["equipmentName"] = e ? e->name() : "";
        m["client"] = r->clientLogin();
        m["start"] = r->startDate().toString("dd.MM.yyyy");
        m["end"] = r->endDate().toString("dd.MM.yyyy");
        m["deposit"] = r->deposit();
        m["total"] = r->totalPrice();
        m["status"] = r->status();
        m["days"] = r->daysCount();
        result.append(m);
    }
    return result;
}

QVariantList AppController::searchRentals(const QString &query, const QString &field) {
    QVariantList result;
    QString q = query.toLower();
    for (Rental *r : m_rentals) {
        bool match = false;
        if (field == "client") match = r->clientLogin().toLower().contains(q);
        else if (field == "status") match = r->status().toLower().contains(q);
        else if (field == "date") {
            match = r->startDate().toString("dd.MM.yyyy").contains(q) ||
                    r->endDate().toString("dd.MM.yyyy").contains(q);
        }
        if (match) {
            QVariantMap m;
            m["id"] = r->id();
            Equipment *e = m_equipmentModel->findById(r->equipmentId());
            m["equipmentName"] = e ? e->name() : "";
            m["client"] = r->clientLogin();
            m["start"] = r->startDate().toString("dd.MM.yyyy");
            m["end"] = r->endDate().toString("dd.MM.yyyy");
            m["deposit"] = r->deposit();
            m["total"] = r->totalPrice();
            m["status"] = r->status();
            m["days"] = r->daysCount();
            result.append(m);
        }
    }
    return result;
}

bool AppController::addRate(const QString &type, double price, double weekly, double seasonal) {
    // Проверяем, что тип не пустой и не содержит только пробелы
    if (type.trimmed().isEmpty()) return false;

    // Проверяем, что цена > 0
    if (price <= 0) return false;

    if (m_rateModel->findByType(type)) return false;
    Rate *r = new Rate(type, price, weekly, seasonal, this);
    m_rates.append(r);
    m_rateModel->addRate(r);
    m_storage->saveRates(m_rates);
    return true;
}

bool AppController::updateRate(const QString &type, double price, double weekly, double seasonal) {
    Rate *r = m_rateModel->findByType(type);
    if (!r) return false;
    r->setPricePerDay(price);
    r->setWeeklyDiscount(weekly);
    r->setSeasonalDiscount(seasonal);
    m_storage->saveRates(m_rates);
    return true;
}

QVariantList AppController::getAllRates() {
    QVariantList result;
    for (Rate *r : m_rates) {
        QVariantMap m;
        m["type"] = r->equipmentType();
        m["price"] = r->pricePerDay();
        m["weekly"] = r->weeklyDiscount();
        m["seasonal"] = r->seasonalDiscount();
        result.append(m);
    }
    return result;
}

// === Reports ===
double AppController::getIncome(const QString &from, const QString &to) {
    QDate f = QDate::fromString(from, "dd.MM.yyyy");
    QDate t = QDate::fromString(to, "dd.MM.yyyy");
    return m_reportManager->calculateIncome(f, t);
}

QVariantList AppController::getEquipmentUsage(const QString &from, const QString &to) {
    QDate f = QDate::fromString(from, "dd.MM.yyyy");
    QDate t = QDate::fromString(to, "dd.MM.yyyy");
    return m_reportManager->getEquipmentUsage(f, t);
}

QVariantMap AppController::getSummary(const QString &from, const QString &to) {
    QDate f = QDate::fromString(from, "dd.MM.yyyy");
    QDate t = QDate::fromString(to, "dd.MM.yyyy");
    return m_reportManager->getSummary(f, t);
}

// === Import/Export ===
bool AppController::exportEquipment(const QString &filePath) {
    bool ok = m_storage->exportEquipment(filePath);
    qDebug() << "[EXPORT] file=" << filePath << "ok=" << ok
             << "count=" << m_equipment.size();
    return ok;
}

bool AppController::importEquipment(const QString &filePath) {
    if (!m_storage->importEquipment(filePath)) return false;

    // Очищаем текущий список
    m_equipmentModel->clear();
    qDeleteAll(m_equipment);
    m_equipment.clear();

    // Загружаем из файла
    m_equipment = m_storage->loadEquipment();

    // Удаляем дубликаты по ID
    QSet<QString> seenIds;
    QList<Equipment*> uniqueEquipment;
    for (Equipment *e : m_equipment) {
        if (!seenIds.contains(e->id())) {
            seenIds.insert(e->id());
            e->setParent(this);
            m_equipmentModel->addEquipment(e);
            uniqueEquipment.append(e);
        } else {
            e->deleteLater();
        }
    }
    m_equipment = uniqueEquipment;

    m_storage->setEquipmentSource(m_equipment);
    m_reportManager->setData(m_rentals, m_equipment);
    emit equipmentChanged();
    return true;
}
