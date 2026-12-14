#include "RateModel.h"

RateModel::RateModel(QObject *parent) : QAbstractListModel(parent) {}

int RateModel::rowCount(const QModelIndex &) const {
    return m_rates.size();
}

QVariant RateModel::data(const QModelIndex &index, int role) const {
    if (index.row() < 0 || index.row() >= m_rates.size())
        return QVariant();
    Rate *r = m_rates[index.row()];
    switch (role) {
    case TypeRole: return r->equipmentType();
    case PriceRole: return r->pricePerDay();
    case WeeklyDiscountRole: return r->weeklyDiscount();
    case SeasonalDiscountRole: return r->seasonalDiscount();
    }
    return QVariant();
}

QHash<int, QByteArray> RateModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[TypeRole] = "rateType";
    roles[PriceRole] = "ratePrice";
    roles[WeeklyDiscountRole] = "rateWeekly";
    roles[SeasonalDiscountRole] = "rateSeasonal";
    return roles;
}

void RateModel::addRate(Rate *r) {
    beginInsertRows(QModelIndex(), m_rates.size(), m_rates.size());
    m_rates.append(r);
    endInsertRows();
}

void RateModel::clear() {
    beginResetModel();
    m_rates.clear();
    endResetModel();
}

QList<Rate*> RateModel::allRates() const {
    return m_rates;
}

Rate* RateModel::findByType(const QString &type) {
    for (Rate *r : m_rates) {
        if (r->equipmentType() == type) return r;
    }
    return nullptr;
}
