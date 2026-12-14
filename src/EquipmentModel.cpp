#include "EquipmentModel.h"

EquipmentModel::EquipmentModel(QObject *parent) : QAbstractListModel(parent) {}

int EquipmentModel::rowCount(const QModelIndex &) const {
    return m_equipment.size();
}

QVariant EquipmentModel::data(const QModelIndex &index, int role) const {
    if (index.row() < 0 || index.row() >= m_equipment.size())
        return QVariant();
    Equipment *eq = m_equipment[index.row()];
    switch (role) {
    case IdRole: return eq->id();
    case NameRole: return eq->name();
    case TypeRole: return eq->type();
    case StatusRole: return eq->status();
    case PriceRole: return eq->pricePerDay();
    case DescriptionRole: return eq->description();
    }
    return QVariant();
}

QHash<int, QByteArray> EquipmentModel::roleNames() const {
    QHash<int, QByteArray> roles;
    roles[IdRole] = "eqId";
    roles[NameRole] = "eqName";
    roles[TypeRole] = "eqType";
    roles[StatusRole] = "eqStatus";
    roles[PriceRole] = "eqPrice";
    roles[DescriptionRole] = "eqDescription";
    return roles;
}

void EquipmentModel::addEquipment(Equipment *eq) {
    beginInsertRows(QModelIndex(), m_equipment.size(), m_equipment.size());
    m_equipment.append(eq);
    endInsertRows();
}

void EquipmentModel::removeEquipment(const QString &id) {
    for (int i = 0; i < m_equipment.size(); ++i) {
        if (m_equipment[i]->id() == id) {
            beginRemoveRows(QModelIndex(), i, i);
            m_equipment.removeAt(i);
            endRemoveRows();
            return;
        }
    }
}

void EquipmentModel::clear() {
    beginResetModel();
    m_equipment.clear();
    endResetModel();
}

Equipment* EquipmentModel::findById(const QString &id) {
    for (Equipment *eq : m_equipment) {
        if (eq->id() == id) return eq;
    }
    return nullptr;
}

QList<Equipment*> EquipmentModel::allEquipment() const {
    return m_equipment;
}

void EquipmentModel::updateStatus(const QString &id, const QString &status) {
    qDebug() << "[MODEL] updateStatus called: id=" << id << "status=" << status;

    for (int i = 0; i < m_equipment.size(); ++i) {
        qDebug() << "[MODEL] Checking equipment at index" << i << "id=" << m_equipment[i]->id();
        if (m_equipment[i]->id() == id) {
            qDebug() << "[MODEL] Found, updating status from" << m_equipment[i]->status() << "to" << status;
            m_equipment[i]->setStatus(status);
            emit dataChanged(index(i), index(i), {StatusRole});
            qDebug() << "[MODEL] dataChanged emitted";
            return;
        }
    }

    qDebug() << "[MODEL] Equipment NOT FOUND in model";
}
