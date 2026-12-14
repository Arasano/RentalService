#include "User.h"

User::User(QObject *parent) : QObject(parent), m_isAdmin(false) {}

User::User(const QString &login, const QString &password, const QString &fullName,
           const QString &phone, bool isAdmin, QObject *parent)
    : QObject(parent), m_login(login), m_password(password),
    m_fullName(fullName), m_phone(phone), m_isAdmin(isAdmin) {}

QString User::login() const { return m_login; }
void User::setLogin(const QString &value) { if (m_login != value) { m_login = value; emit loginChanged(); } }

QString User::password() const { return m_password; }
void User::setPassword(const QString &value) { if (m_password != value) { m_password = value; emit passwordChanged(); } }

QString User::fullName() const { return m_fullName; }
void User::setFullName(const QString &value) { if (m_fullName != value) { m_fullName = value; emit fullNameChanged(); } }

QString User::phone() const { return m_phone; }
void User::setPhone(const QString &value) { if (m_phone != value) { m_phone = value; emit phoneChanged(); } }

bool User::isAdmin() const { return m_isAdmin; }
void User::setIsAdmin(bool value) { if (m_isAdmin != value) { m_isAdmin = value; emit isAdminChanged(); } }
