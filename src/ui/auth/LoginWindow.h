#pragma once
#include <QDialog>

class QLineEdit;
class QPushButton;
class QLabel;

class LoginWindow : public QDialog
{
    Q_OBJECT
public:
    explicit LoginWindow(QWidget* parent = nullptr);
private slots:
    void onSignIn();
    void onTogglePassword();
private:
    void setupUi();
    QLineEdit*   m_email    = nullptr;
    QLineEdit*   m_password = nullptr;
    QPushButton* m_signIn   = nullptr;
    QPushButton* m_eyeBtn   = nullptr;
    QLabel*      m_error    = nullptr;
    bool         m_pwdVis   = false;
};
