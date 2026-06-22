#include "Session.h"
Session& Session::instance()           { static Session s; return s; }
void Session::set(const UserSession& u){ m_user = u; }
void Session::clear()                  { m_user = UserSession{}; }
const UserSession& Session::current() const { return m_user; }
bool Session::isLoggedIn() const       { return m_user.isValid(); }
