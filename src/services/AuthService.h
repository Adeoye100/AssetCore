#pragma once
#include <QString>
#include "../core/Session.h"

class AuthService {
public:
    // SHA-256(email:password) — no external libs, pure Qt
    static QString hashPassword(const QString& password, const QString& email);
    static bool    login(const QString& email, const QString& password, UserSession& out);
    static void    logout();
    // Seeds admin@company.com / admin123 if no user has a password yet
    static void    ensureDefaultAdmin();
};
