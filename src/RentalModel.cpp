#include "RentalModel.h"

RentalModel::RentalModel(QObject *parent) : QAbstractListModel(parent) {}

int RentalModel::rowCount(const QModelIndex &) const {
    return m_rentals.size();
}

QVariant RentalModel::data(const QModelIndex &index, int role) const {
    if (index.row() < 0 || index.row() >= m_rentals.size())
        return QVariant();
    Rental *r = m_rentals[index.row()];
    switch (role) {
    case IdRole: return r->id();
    case EquipmentIdRole: return r->equipmentId();
    case ClientLoginRole: return r->clientLogin();
    case StartDateRole: return r->startDate().toString("dd.MM.yyyy");
    case EndDateRole: return r->endDate().toString("dd.MM.yyyy");
    case DepositRole: return r->deposit();
    case TotalPriceRole: return r->totalPrice();
    case StatusRole: return r->status();
    case DaysCountRole: return r->daysCount();
    }
    return QVariant();
}

QHash<int, QByteArray> RentalModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "rentalId";
    roles[EquipmentIdRole] = "rentalEquipmentId";
    roles[ClientLoginRole] = "rentalClient";
    roles[StartDateRole] = "rentalStart";
    roles[EndDateRole] = "rentalEnd";
    roles[DepositRole] = "rentalDeposit";
    roles[TotalPriceRole] = "rentalTotal";
    roles[StatusRole] = "rentalStatus";
    roles[DaysCountRole] = "rentalDays";
    return roles;
}

void RentalModel::addRental(Rental *r) {
    beginInsertRows(QModelIndex(), m_rentals.size(), m_rentals.size());
    m_rentals.append(r);
    endInsertRows();
}

void RentalModel::clear() {
    beginResetModel();
    m_rentals.clear();
    endResetModel();
}

QList<Rental*> RentalModel::allRentals() const {
    return m_rentals;
}

QList<Rental*> RentalModel::byClient(const QString &clientLogin) const {
    QList<Rental*> result;
    for (Rental *r : m_rentals) {
        if (r->clientLogin() == clientLogin) result.append(r);
    }
    return result;
}

void RentalModel::updateStatus(const QString &id, const QString &status) {
    for (int i = 0; i < m_rentals.size(); ++i) {
        if (m_rentals[i]->id() == id) {
            m_rentals[i]->setStatus(status);
            emit dataChanged(index(i), index(i), {StatusRole});
            return;
        }
    }
}
