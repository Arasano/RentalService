#ifndef EQUIPMENTMODEL_H
#define EQUIPMENTMODEL_H

#include <QAbstractListModel>
#include <QList>
#include "Equipment.h"

class EquipmentModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        TypeRole,
        StatusRole,
        PriceRole,
        DescriptionRole
    };

    explicit EquipmentModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addEquipment(Equipment *eq);
    void removeEquipment(const QString &id);
    void clear();
    Equipment* findById(const QString &id);
    QList<Equipment*> allEquipment() const;

public slots:
    void updateStatus(const QString &id, const QString &status);

private:
    QList<Equipment*> m_equipment;
};

#endif // EQUIPMENTMODEL_H
