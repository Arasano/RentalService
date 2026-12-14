#ifndef REPORTMANAGER_H
#define REPORTMANAGER_H

#include <QObject>
#include <QList>
#include <QDate>
#include <QVariantMap>
#include "Rental.h"
#include "Equipment.h"

class ReportManager : public QObject
{
    Q_OBJECT
public:
    explicit ReportManager(QObject *parent = nullptr);

    void setData(const QList<Rental*> &rentals, const QList<Equipment*> &equipment);

    Q_INVOKABLE double calculateIncome(const QDate &from, const QDate &to);
    Q_INVOKABLE QVariantList getEquipmentUsage(const QDate &from, const QDate &to);
    Q_INVOKABLE QVariantMap getSummary(const QDate &from, const QDate &to);

private:
    QList<Rental*> m_rentals;
    QList<Equipment*> m_equipment;
};

#endif // REPORTMANAGER_H
