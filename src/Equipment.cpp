#include "Equipment.h"

Equipment::Equipment(QObject *parent) : QObject(parent), m_pricePerDay(0) {}

Equipment::Equipment(const QString &id, const QString &name, const QString &type,
                     const QString &status, double pricePerDay, const QString &description,
                     QObject *parent)
    : QObject(parent), m_id(id), m_name(name), m_type(type),
    m_status(status), m_pricePerDay(pricePerDay), m_description(description) {}

QString Equipment::id() const { return m_id; }
void Equipment::setId(const QString &value) { if (m_id != value) { m_id = value; emit idChanged(); } }

QString Equipment::name() const { return m_name; }
void Equipment::setName(const QString &value) { if (m_name != value) { m_name = value; emit nameChanged(); } }

QString Equipment::type() const { return m_type; }
void Equipment::setType(const QString &value) { if (m_type != value) { m_type = value; emit typeChanged(); } }

QString Equipment::status() const { return m_status; }
void Equipment::setStatus(const QString &value) { if (m_status != value) { m_status = value; emit statusChanged(); } }

double Equipment::pricePerDay() const { return m_pricePerDay; }
void Equipment::setPricePerDay(double value) { if (m_pricePerDay != value) { m_pricePerDay = value; emit pricePerDayChanged(); } }

QString Equipment::description() const { return m_description; }
void Equipment::setDescription(const QString &value) { if (m_description != value) { m_description = value; emit descriptionChanged(); } }
