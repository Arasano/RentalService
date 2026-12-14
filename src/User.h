#ifndef USER_H
#define USER_H

#include <QObject>
#include <QString>

class User : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString login READ login WRITE setLogin NOTIFY loginChanged)
    Q_PROPERTY(QString password READ password WRITE setPassword NOTIFY passwordChanged)
    Q_PROPERTY(QString fullName READ fullName WRITE setFullName NOTIFY fullNameChanged)
    Q_PROPERTY(QString phone READ phone WRITE setPhone NOTIFY phoneChanged)
    Q_PROPERTY(bool isAdmin READ isAdmin WRITE setIsAdmin NOTIFY isAdminChanged)

public:
    explicit User(QObject *parent = nullptr);
    User(const QString &login, const QString &password, const QString &fullName,
         const QString &phone, bool isAdmin, QObject *parent = nullptr);

    QString login() const;
    void setLogin(const QString &value);
    QString password() const;
    void setPassword(const QString &value);
    QString fullName() const;
    void setFullName(const QString &value);
    QString phone() const;
    void setPhone(const QString &value);
    bool isAdmin() const;
    void setIsAdmin(bool value);

signals:
    void loginChanged();
    void passwordChanged();
    void fullNameChanged();
    void phoneChanged();
    void isAdminChanged();

private:
    QString m_login;
    QString m_password;
    QString m_fullName;
    QString m_phone;
    bool m_isAdmin;
};

#endif // USER_H
