#ifndef RENTAL_H
#define RENTAL_H

#include <QObject>
#include <QString>
#include <QDate>

class Rental : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString id READ id WRITE setId NOTIFY idChanged)
    Q_PROPERTY(QString equipmentId READ equipmentId WRITE setEquipmentId NOTIFY equipmentIdChanged)
    Q_PROPERTY(QString clientLogin READ clientLogin WRITE setClientLogin NOTIFY clientLoginChanged)
    Q_PROPERTY(QDate startDate READ startDate WRITE setStartDate NOTIFY startDateChanged)
    Q_PROPERTY(QDate endDate READ endDate WRITE setEndDate NOTIFY endDateChanged)
    Q_PROPERTY(double deposit READ deposit WRITE setDeposit NOTIFY depositChanged)
    Q_PROPERTY(double totalPrice READ totalPrice WRITE setTotalPrice NOTIFY totalPriceChanged)
    Q_PROPERTY(QString status READ status WRITE setStatus NOTIFY statusChanged)

public:
    explicit Rental(QObject *parent = nullptr);
    Rental(const QString &id, const QString &equipmentId, const QString &clientLogin,
           const QDate &startDate, const QDate &endDate, double deposit,
           double totalPrice, const QString &status, QObject *parent = nullptr);

    QString id() const;
    void setId(const QString &value);
    QString equipmentId() const;
    void setEquipmentId(const QString &value);
    QString clientLogin() const;
    void setClientLogin(const QString &value);
    QDate startDate() const;
    void setStartDate(const QDate &value);
    QDate endDate() const;
    void setEndDate(const QDate &value);
    double deposit() const;
    void setDeposit(double value);
    double totalPrice() const;
    void setTotalPrice(double value);
    QString status() const;
    void setStatus(const QString &value);
    int daysCount() const;

signals:
    void idChanged();
    void equipmentIdChanged();
    void clientLoginChanged();
    void startDateChanged();
    void endDateChanged();
    void depositChanged();
    void totalPriceChanged();
    void statusChanged();

private:
    QString m_id;
    QString m_equipmentId;
    QString m_clientLogin;
    QDate m_startDate;
    QDate m_endDate;
    double m_deposit;
    double m_totalPrice;
    QString m_status; // "активна", "завершена", "отменена"
};

#endif // RENTAL_H
