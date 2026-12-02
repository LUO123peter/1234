#include "logindialog.h"
#include "dbmanager.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSqlQuery>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("登录");
    setMinimumWidth(360);

    auto *title = new QLabel("欢迎使用诊疗测试系统");
    QFont f = title->font();
    f.setPointSize(14);
    title->setFont(f);
    title->setAlignment(Qt::AlignCenter);

    m_editUser = new QLineEdit("admin");
    m_editPwd = new QLineEdit("123456");
    m_editPwd->setEchoMode(QLineEdit::Password);

    m_btnLogin = new QPushButton("登录");
    m_btnReg = new QPushButton("注册");
    m_labelTip = new QLabel;
    m_labelTip->setStyleSheet("color:red;");

    auto *form = new QFormLayout;
    form->addRow("用户名：", m_editUser);
    form->addRow("密  码：", m_editPwd);

    auto *btnRow = new QHBoxLayout;
    btnRow->addWidget(m_btnReg);
    btnRow->addWidget(m_btnLogin);

    auto *main = new QVBoxLayout(this);
    main->addWidget(title);
    main->addSpacing(20);
    main->addLayout(form);
    main->addLayout(btnRow);
    main->addWidget(m_labelTip);

    connect(m_btnLogin, &QPushButton::clicked, this, &LoginDialog::onLogin);
    connect(m_btnReg, &QPushButton::clicked, this, [this]() {
        QMessageBox::information(this, "注册", "演示账号已由管理员预置，可直接使用 admin / 123456 登录。");
    });
}

void LoginDialog::onLogin()
{
    const QString user = m_editUser->text().trimmed();
    const QString pwd = m_editPwd->text();

    if (user.isEmpty() || pwd.isEmpty()) {
        m_labelTip->setText("用户名和密码不能为空");
        return;
    }

    if (!DbManager::instance().isOpen()) {
        m_labelTip->setText("数据库未连接，无法登录");
        return;
    }

    QString fullName;
    if (DbManager::instance().checkLogin(user, pwd, &fullName)) {
        m_user = user;
        m_fullName = fullName;
        DbManager::instance().logEvent(user, "登录系统");
        accept();
    } else {
        m_labelTip->setText("用户名或密码错误");
        DbManager::instance().logEvent(user, "登录失败：凭据错误");
    }
}
