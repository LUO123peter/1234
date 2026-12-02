#include <QApplication>
#include <QMessageBox>
#include "dbmanager.h"
#include "logindialog.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("HospitalMgmt");

    QString err;
    if (!DbManager::instance().open(&err)) {
        QMessageBox::critical(nullptr, "数据库连接失败", err);
        return 1;
    }

    LoginDialog login;
    if (login.exec() != QDialog::Accepted)
        return 0;

    MainWindow w(login.currentUser(), login.currentFullName());
    w.show();
    return app.exec();
}
