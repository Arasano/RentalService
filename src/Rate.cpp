#include "Rate.h"

Rate::Rate(QObject *parent) : QObject(parent), m_pricePerDay(0), m_weeklyDiscount(0), m_seasonalDiscount(0) {}

Rate::Rate(const QString &equipmentType, double pricePerDay,
           double weeklyDiscount, double seasonalDiscount, QObject *parent)
    : QObject(parent), m_equipmentType(equipmentType), m_pricePerDay(pricePerDay),
    m_weeklyDiscount(weeklyDiscount), m_seasonalDiscount(seasonalDiscount) {}

QString Rate::equipmentType() const { return m_equipmentType; }
void Rate::setEquipmentType(const QString &value) { if (m_equipmentType != value) { m_equipmentType = value; emit equipmentTypeChanged(); } }

double Rate::pricePerDay() const { return m_pricePerDay; }
void Rate::setPricePerDay(double value) { if (m_pricePerDay != value) { m_pricePerDay = value; emit pricePerDayChanged(); } }

double Rate::weeklyDiscount() const { return m_weeklyDiscount; }
void Rate::setWeeklyDiscount(double value) { if (m_weeklyDiscount != value) { m_weeklyDiscount = value; emit weeklyDiscountChanged(); } }

double Rate::seasonalDiscount() const { return m_seasonalDiscount; }
void Rate::setSeasonalDiscount(double value) { if (m_seasonalDiscount != value) { m_seasonalDiscount = value; emit seasonalDiscountChanged(); } }
