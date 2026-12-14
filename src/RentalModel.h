#ifndef RENTALMODEL_H
#define RENTALMODEL_H

#include <QAbstractListModel>
#include <QList>
#include "Rental.h"

class RentalModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        EquipmentIdRole,
        ClientLoginRole,
        StartDateRole,
        EndDateRole,
        DepositRole,
        TotalPriceRole,
        StatusRole,
        DaysCountRole
    };

    explicit RentalModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addRental(Rental *r);
    void clear();
    QList<Rental*> allRentals() const;
    QList<Rental*> byClient(const QString &clientLogin) const;

public slots:
    void updateStatus(const QString &id, const QString &status);

private:
    QList<Rental*> m_rentals;
};

#endif // RENTALMODEL_H
