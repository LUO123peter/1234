#include "dbmanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDateTime>
#include <QDebug>

DbManager &DbManager::instance()
{
    static DbManager inst;
    return inst;
}

DbManager::DbManager(QObject *parent)
    : QObject(parent)
{
}

bool DbManager::open(QString *errorMsg)
{
    if (m_opened)
        return true;

    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        if (errorMsg)
            *errorMsg = "缺少 SQLite 驱动（QSQLITE），无法打开数据库。";
        return false;
    }

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("hospital.db");   // 与可执行文件同目录的 SQLite 文件

    if (!m_db.open()) {
        if (errorMsg)
            *errorMsg = "数据库连接失败：" + m_db.lastError().text();
        return false;
    }

    m_opened = true;
    initSchema();
    seedData();
    return true;
}

QSqlDatabase DbManager::database() const
{
    return m_db;
}

bool DbManager::isOpen() const
{
    return m_opened && m_db.isOpen();
}

void DbManager::initSchema()
{
    QSqlQuery q(m_db);

    // 用户表（登录账号）
    q.exec(R"(CREATE TABLE IF NOT EXISTS User (
        ID          TEXT PRIMARY KEY,
        FULLNAME    TEXT,
        USERNAME    TEXT UNIQUE,
        PASSWORD    TEXT
    ))");

    // 患者表（字段参照实验参考设计，字段大小调整至合适值）
    q.exec(R"(CREATE TABLE IF NOT EXISTS Patient (
        ID            TEXT PRIMARY KEY,
        ID_CARD       TEXT(20),
        NAME          TEXT(50),
        SEX           INTEGER,
        DOB           TEXT,
        HEIGHT        REAL,
        WEIGHT        REAL,
        MOBILEPHONE   TEXT(20),
        AGE           INTEGER,
        CREATEDTIMESTAMP TEXT
    ))");

    // 科室表
    q.exec(R"(CREATE TABLE IF NOT EXISTS Department (
        ID    TEXT PRIMARY KEY,
        NAME  TEXT(50)
    ))");

    // 医生表
    q.exec(R"(CREATE TABLE IF NOT EXISTS Doctor (
        ID           TEXT PRIMARY KEY,
        EMPLOYEENO   TEXT(20),
        NAME         TEXT(50),
        DEPARTMENT_ID TEXT
    ))");

    // 操作历史表
    q.exec(R"(CREATE TABLE IF NOT EXISTS History (
        ID         INTEGER PRIMARY KEY AUTOINCREMENT,
        USER_ID    TEXT,
        EVENT      TEXT,
        TIMESTAMP  TEXT
    ))");
}

void DbManager::seedData()
{
    QSqlQuery q(m_db);

    // 默认管理员账号：admin / 123456
    q.prepare("SELECT COUNT(*) FROM User WHERE USERNAME = ?");
    q.addBindValue("admin");
    q.exec();
    if (q.next() && q.value(0).toInt() == 0) {
        q.prepare("INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD) VALUES (?, ?, ?, ?)");
        q.addBindValue("U001");
        q.addBindValue("管理员");
        q.addBindValue("admin");
        q.addBindValue("123456");
        q.exec();
    }

    // 初始科室
    q.exec("SELECT COUNT(*) FROM Department");
    if (q.next() && q.value(0).toInt() == 0) {
        q.exec("INSERT INTO Department (ID, NAME) VALUES ('D01', '内科')");
        q.exec("INSERT INTO Department (ID, NAME) VALUES ('D02', '外科')");
        q.exec("INSERT INTO Department (ID, NAME) VALUES ('D03', '儿科')");
    }

    // 初始患者示例数据
    q.exec("SELECT COUNT(*) FROM Patient");
    if (q.next() && q.value(0).toInt() == 0) {
        QSqlQuery ins(m_db);
        ins.prepare(R"(INSERT INTO Patient
            (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP)
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?))");
        ins.addBindValue("P001"); ins.addBindValue("441900199001011234");
        ins.addBindValue("张三"); ins.addBindValue(1); ins.addBindValue("1990-01-01");
        ins.addBindValue(172.5); ins.addBindValue(68.0); ins.addBindValue("13800000001");
        ins.addBindValue(36); ins.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        ins.exec();
        ins.addBindValue("P002"); ins.addBindValue("441900199505054321");
        ins.addBindValue("李四"); ins.addBindValue(0); ins.addBindValue("1995-05-05");
        ins.addBindValue(160.0); ins.addBindValue(55.0); ins.addBindValue("13800000002");
        ins.addBindValue(31); ins.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        ins.exec();
    }
}

bool DbManager::checkLogin(const QString &user, const QString &password, QString *fullName)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT FULLNAME FROM User WHERE USERNAME = ? AND PASSWORD = ?");
    q.addBindValue(user);
    q.addBindValue(password);
    q.exec();
    if (q.next()) {
        if (fullName)
            *fullName = q.value(0).toString();
        return true;
    }
    return false;
}

void DbManager::logEvent(const QString &userId, const QString &event)
{
    if (!isOpen())
        return;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO History (USER_ID, EVENT, TIMESTAMP) VALUES (?, ?, ?)");
    q.addBindValue(userId);
    q.addBindValue(event);
    q.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    q.exec();
}
