#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>

// 数据库单例：负责 SQLite 连接、建表、初始账号、操作记录写入
class DbManager : public QObject
{
    Q_OBJECT
public:
    static DbManager &instance();

    bool open(QString *errorMsg = nullptr);   // 打开并初始化数据库
    QSqlDatabase database() const;
    bool isOpen() const;

    // 操作日志：记录一次增/删/改/登录等行为
    void logEvent(const QString &userId, const QString &event);
    // 校验登录凭据，返回是否成功
    bool checkLogin(const QString &user, const QString &password, QString *fullName = nullptr);

private:
    explicit DbManager(QObject *parent = nullptr);
    void initSchema();
    void seedData();

    QSqlDatabase m_db;
    bool m_opened = false;
};

#endif // DBMANAGER_H
