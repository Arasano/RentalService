#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <QObject>
#include <QString>

class Equipment : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString id READ id WRITE setId NOTIFY idChanged)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(QString type READ type WRITE setType NOTIFY typeChanged)
    Q_PROPERTY(QString status READ status WRITE setStatus NOTIFY statusChanged)
    Q_PROPERTY(double pricePerDay READ pricePerDay WRITE setPricePerDay NOTIFY pricePerDayChanged)
    Q_PROPERTY(QString description READ description WRITE setDescription NOTIFY descriptionChanged)

public:
    explicit Equipment(QObject *parent = nullptr);
    Equipment(const QString &id, const QString &name, const QString &type,
              const QString &status, double pricePerDay, const QString &description,
              QObject *parent = nullptr);

    QString id() const;
    void setId(const QString &value);
    QString name() const;
    void setName(const QString &value);
    QString type() const;
    void setType(const QString &value);
    QString status() const;
    void setStatus(const QString &value);
    double pricePerDay() const;
    void setPricePerDay(double value);
    QString description() const;
    void setDescription(const QString &value);

signals:
    void idChanged();
    void nameChanged();
    void typeChanged();
    void statusChanged();
    void pricePerDayChanged();
    void descriptionChanged();

private:
    QString m_id;
    QString m_name;
    QString m_type;
    QString m_status; // "свободен" или "в аренде"
    double m_pricePerDay;
    QString m_description;
};

#endif // EQUIPMENT_H
