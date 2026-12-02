#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);

    QString currentUser() const { return m_user; }
    QString currentFullName() const { return m_fullName; }

private slots:
    void onLogin();

private:
    QLineEdit *m_editUser;
    QLineEdit *m_editPwd;
    QPushButton *m_btnLogin;
    QPushButton *m_btnReg;
    QLabel *m_labelTip;
    QString m_user;
    QString m_fullName;
};

#endif // LOGINDIALOG_H
