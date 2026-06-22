#pragma once
#include <QString>
#include <QStringList>

struct UserSession {
    int     id         = -1;
    QString fullName;
    QString email;
    QString role;
    QString department;
    QString position;
    bool isValid() const { return id > 0; }
    QString initials() const {
        if (fullName.trimmed().isEmpty()) return "?";
        const auto parts = fullName.trimmed().split(' ', Qt::SkipEmptyParts);
        QString ini;
        for (const auto& p : parts) ini += p[0].toUpper();
        return ini.left(2);
    }
};

class Session {
public:
    static Session&     instance();
    void                set(const UserSession& u);
    void                clear();
    const UserSession&  current() const;
    bool                isLoggedIn() const;
private:
    Session() = default;
    UserSession m_user;
};
