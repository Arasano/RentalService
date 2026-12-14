#ifndef PRICINGSTRATEGY_H
#define PRICINGSTRATEGY_H

#include <QObject>
#include <QDate>

// Абстрактный класс стратегии
class PricingStrategy : public QObject
{
    Q_OBJECT
public:
    explicit PricingStrategy(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~PricingStrategy() = default;
    virtual double calculate(double basePricePerDay, int days) = 0;
    virtual QString name() const = 0;
};

// Конкретная стратегия: по дням
class DailyPricingStrategy : public PricingStrategy
{
    Q_OBJECT
public:
    explicit DailyPricingStrategy(QObject *parent = nullptr) : PricingStrategy(parent) {}
    double calculate(double basePricePerDay, int days) override {
        return basePricePerDay * days;
    }
    QString name() const override { return "По дням"; }
};

// Конкретная стратегия: недельная скидка
class WeeklyPricingStrategy : public PricingStrategy
{
    Q_OBJECT
public:
    explicit WeeklyPricingStrategy(QObject *parent = nullptr) : PricingStrategy(parent) {}
    double calculate(double basePricePerDay, int days) override {
        double total = basePricePerDay * days;
        if (days >= 7) total *= 0.9; // 10% скидка за неделю
        return total;
    }
    QString name() const override { return "Недельная"; }
};

// Конкретная стратегия: сезонная скидка
class SeasonalPricingStrategy : public PricingStrategy
{
    Q_OBJECT
public:
    explicit SeasonalPricingStrategy(QObject *parent = nullptr) : PricingStrategy(parent) {}
    double calculate(double basePricePerDay, int days) override {
        double total = basePricePerDay * days;
        QDate now = QDate::currentDate();
        int month = now.month();
        // Сезонная скидка летом и зимой
        if ((month >= 6 && month <= 8) || month == 12 || month <= 2) {
            total *= 0.85; // 15% скидка
        }
        return total;
    }
    QString name() const override { return "Сезонная"; }
};

#endif // PRICINGSTRATEGY_H
