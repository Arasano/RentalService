#ifndef RATEMODEL_H
#define RATEMODEL_H

#include <QAbstractListModel>
#include <QList>
#include "Rate.h"

class RateModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        TypeRole = Qt::UserRole + 1,
        PriceRole,
        WeeklyDiscountRole,
        SeasonalDiscountRole
    };

    explicit RateModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addRate(Rate *r);
    void clear();
    QList<Rate*> allRates() const;
    Rate* findByType(const QString &type);

private:
    QList<Rate*> m_rates;
};

#endif // RATEMODEL_H
