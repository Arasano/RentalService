#ifndef RATE_H
#define RATE_H

#include <QObject>
#include <QString>

class Rate : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString equipmentType READ equipmentType WRITE setEquipmentType NOTIFY equipmentTypeChanged)
    Q_PROPERTY(double pricePerDay READ pricePerDay WRITE setPricePerDay NOTIFY pricePerDayChanged)
    Q_PROPERTY(double weeklyDiscount READ weeklyDiscount WRITE setWeeklyDiscount NOTIFY weeklyDiscountChanged)
    Q_PROPERTY(double seasonalDiscount READ seasonalDiscount WRITE setSeasonalDiscount NOTIFY seasonalDiscountChanged)

public:
    explicit Rate(QObject *parent = nullptr);
    Rate(const QString &equipmentType, double pricePerDay,
         double weeklyDiscount, double seasonalDiscount, QObject *parent = nullptr);

    QString equipmentType() const;
    void setEquipmentType(const QString &value);
    double pricePerDay() const;
    void setPricePerDay(double value);
    double weeklyDiscount() const;
    void setWeeklyDiscount(double value);
    double seasonalDiscount() const;
    void setSeasonalDiscount(double value);

signals:
    void equipmentTypeChanged();
    void pricePerDayChanged();
    void weeklyDiscountChanged();
    void seasonalDiscountChanged();

private:
    QString m_equipmentType;
    double m_pricePerDay;
    double m_weeklyDiscount;   // в долях: 0.1 = 10%
    double m_seasonalDiscount;
};

#endif // RATE_H
