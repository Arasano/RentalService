#include "ReportManager.h"
#include <QDebug>

ReportManager::ReportManager(QObject *parent) : QObject(parent) {}

void ReportManager::setData(const QList<Rental*> &rentals, const QList<Equipment*> &equipment) {
    m_rentals = rentals;
    m_equipment = equipment;
}

double ReportManager::calculateIncome(const QDate &from, const QDate &to) {
    double total = 0;
    for (Rental *r : m_rentals) {
        if (r->status() != "завершена") continue;
        // Пересечение периодов вместо полного вхождения
        if (r->endDate() >= from && r->startDate() <= to) {
            total += r->totalPrice();
        }
    }
    qDebug() << "[INCOME] from=" << from.toString("dd.MM.yyyy")
             << "to=" << to.toString("dd.MM.yyyy") << "total=" << total;
    return total;
}

QVariantList ReportManager::getEquipmentUsage(const QDate &from, const QDate &to) {
    QVariantList result;
    QMap<QString, int> usageCount;

    // Инициализация счётчиков для всей техники
    for (Equipment *e : m_equipment) {
        usageCount[e->id()] = 0;
        qDebug() << "[USAGE] Init equipment:" << e->id() << e->name();
    }

    // Подсчёт аренд
    qDebug() << "[USAGE] Period: from=" << from.toString("dd.MM.yyyy")
             << "to=" << to.toString("dd.MM.yyyy");
    qDebug() << "[USAGE] Total rentals in list:" << m_rentals.size();

    for (Rental *r : m_rentals) {
        qDebug() << "[USAGE] Checking rental:" << r->id()
        << "eqId=" << r->equipmentId()
        << "start=" << r->startDate().toString("dd.MM.yyyy")
        << "end=" << r->endDate().toString("dd.MM.yyyy")
        << "status=" << r->status();

        // Условие пересечения периодов
        if (r->endDate() >= from && r->startDate() <= to) {
            qDebug() << "[USAGE] MATCH! Incrementing count for" << r->equipmentId();
            usageCount[r->equipmentId()]++;
        } else {
            qDebug() << "[USAGE] NO MATCH: endDate < from?" << (r->endDate() < from)
            << "startDate > to?" << (r->startDate() > to);
        }
    }

    for (Equipment *e : m_equipment) {
        QVariantMap item;
        item["id"] = e->id();
        item["name"] = e->name();
        item["type"] = e->type();
        item["rentalsCount"] = QVariant(static_cast<double>(usageCount[e->id()]));  // ← явное приведение к double
        qDebug() << "[USAGE] Result:" << e->name() << "count=" << usageCount[e->id()];
        result.append(item);
    }

    return result;
}

QVariantMap ReportManager::getSummary(const QDate &from, const QDate &to) {
    QVariantMap summary;
    summary["income"] = calculateIncome(from, to);
    int totalEquipment = m_equipment.size();
    int rentedNow = 0;
    for (Equipment *e : m_equipment) {
        if (e->status() == "в аренде") rentedNow++;
    }
    summary["totalEquipment"] = totalEquipment;
    summary["rentedNow"] = rentedNow;
    summary["freeNow"] = totalEquipment - rentedNow;
    return summary;
}
