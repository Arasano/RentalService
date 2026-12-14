#include "Rental.h"

Rental::Rental(QObject *parent) : QObject(parent), m_deposit(0), m_totalPrice(0) {}

Rental::Rental(const QString &id, const QString &equipmentId, const QString &clientLogin,
               const QDate &startDate, const QDate &endDate, double deposit,
               double totalPrice, const QString &status, QObject *parent)
    : QObject(parent), m_id(id), m_equipmentId(equipmentId), m_clientLogin(clientLogin),
    m_startDate(startDate), m_endDate(endDate), m_deposit(deposit),
    m_totalPrice(totalPrice), m_status(status) {}

QString Rental::id() const { return m_id; }
void Rental::setId(const QString &value) { if (m_id != value) { m_id = value; emit idChanged(); } }

QString Rental::equipmentId() const { return m_equipmentId; }
void Rental::setEquipmentId(const QString &value) { if (m_equipmentId != value) { m_equipmentId = value; emit equipmentIdChanged(); } }

QString Rental::clientLogin() const { return m_clientLogin; }
void Rental::setClientLogin(const QString &value) { if (m_clientLogin != value) { m_clientLogin = value; emit clientLoginChanged(); } }

QDate Rental::startDate() const { return m_startDate; }
void Rental::setStartDate(const QDate &value) { if (m_startDate != value) { m_startDate = value; emit startDateChanged(); } }

QDate Rental::endDate() const { return m_endDate; }
void Rental::setEndDate(const QDate &value) { if (m_endDate != value) { m_endDate = value; emit endDateChanged(); } }

double Rental::deposit() const { return m_deposit; }
void Rental::setDeposit(double value) { if (m_deposit != value) { m_deposit = value; emit depositChanged(); } }

double Rental::totalPrice() const { return m_totalPrice; }
void Rental::setTotalPrice(double value) { if (m_totalPrice != value) { m_totalPrice = value; emit totalPriceChanged(); } }

QString Rental::status() const { return m_status; }
void Rental::setStatus(const QString &value) { if (m_status != value) { m_status = value; emit statusChanged(); } }

int Rental::daysCount() const {
    if (!m_startDate.isValid() || !m_endDate.isValid()) return 0;
    return m_startDate.daysTo(m_endDate) + 1;
}
