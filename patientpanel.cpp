#include "patientpanel.h"
#include "patientdialog.h"
#include "dbmanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QHeaderView>
#include <QDateTime>

PatientPanel::PatientPanel(const QString &user, QWidget *parent)
    : QWidget(parent), m_user(user)
{
    auto *head = new QHBoxLayout;
    auto *back = new QPushButton("返回");
    auto *title = new QLabel("患者管理");
    title->setAlignment(Qt::AlignCenter);

    m_editSearch = new QLineEdit;
    m_editSearch->setPlaceholderText("按姓名 / 手机号 / 身份证 查询");
    m_btnSearch = new QPushButton("查找");
    m_btnAdd = new QPushButton("添加");
    m_btnDel = new QPushButton("删除");
    m_btnEdit = new QPushButton("修改");

    head->addWidget(back);
    head->addWidget(m_editSearch, 1);
    head->addWidget(m_btnSearch);
    head->addWidget(m_btnAdd);
    head->addWidget(m_btnDel);
    head->addWidget(m_btnEdit);

    m_view = new QTableView;
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->horizontalHeader()->setStretchLastSection(true);

    auto *lay = new QVBoxLayout(this);
    lay->addLayout(head);
    lay->addWidget(m_view);

    setupModel();

    connect(back, &QPushButton::clicked, this, &PatientPanel::backToHome);
    connect(m_btnSearch, &QPushButton::clicked, this, &PatientPanel::onSearch);
    connect(m_btnAdd, &QPushButton::clicked, this, &PatientPanel::onAdd);
    connect(m_btnEdit, &QPushButton::clicked, this, &PatientPanel::onEdit);
    connect(m_btnDel, &QPushButton::clicked, this, &PatientPanel::onDelete);
    connect(m_view, &QTableView::doubleClicked, this, &PatientPanel::onEdit);
}

void PatientPanel::setupModel()
{
    m_model = new QSqlTableModel(this, DbManager::instance().database());
    m_model->setTable("Patient");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->select();

    m_model->setHeaderData(0, Qt::Horizontal, "ID");
    m_model->setHeaderData(1, Qt::Horizontal, "身份证号");
    m_model->setHeaderData(2, Qt::Horizontal, "姓名");
    m_model->setHeaderData(3, Qt::Horizontal, "性别");
    m_model->setHeaderData(4, Qt::Horizontal, "出生日期");
    m_model->setHeaderData(5, Qt::Horizontal, "身高(cm)");
    m_model->setHeaderData(6, Qt::Horizontal, "体重(kg)");
    m_model->setHeaderData(7, Qt::Horizontal, "手机号");
    m_model->setHeaderData(8, Qt::Horizontal, "年龄");
    m_model->setHeaderData(9, Qt::Horizontal, "创建时间");

    m_view->setModel(m_model);
    m_view->resizeColumnsToContents();
}

void PatientPanel::refreshModel()
{
    m_model->select();
}

void PatientPanel::onSearch()
{
    const QString key = m_editSearch->text().trimmed();
    if (key.isEmpty()) {
        m_model->setFilter("");
    } else {
        // 模糊匹配姓名、手机号、身份证
        QString safe = key;
        safe.replace("'", "''");
        m_model->setFilter(QString("NAME LIKE '%%1%' OR MOBILEPHONE LIKE '%%1%' OR ID_CARD LIKE '%%1%'").arg(safe));
    }
    m_model->select();

    if (m_model->rowCount() == 0) {
        QMessageBox::information(this, "查询结果", "未找到符合条件的患者记录。");
    }
}

bool PatientPanel::collectSelected(PatientRecord &rec)
{
    int row = m_view->currentIndex().row();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择一条记录。");
        return false;
    }

    auto val = [&](int col) { return m_model->index(row, col).data(); };
    rec.id = val(0).toString();
    rec.idCard = val(1).toString();
    rec.name = val(2).toString();
    rec.sex = val(3).toInt();
    rec.dob = val(4).toString();
    rec.height = val(5).toDouble();
    rec.weight = val(6).toDouble();
    rec.mobile = val(7).toString();
    rec.age = val(8).toInt();
    rec.createdAt = val(9).toString();
    return true;
}

void PatientPanel::onAdd()
{
    PatientDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    PatientRecord r = dlg.record();

    // 必要字段校验
    if (r.id.isEmpty() || r.name.isEmpty()) {
        QMessageBox::warning(this, "校验失败", "ID 和姓名为必填项。");
        return;
    }

    QSqlQuery q(DbManager::instance().database());
    q.prepare("SELECT COUNT(*) FROM Patient WHERE ID = ?");
    q.addBindValue(r.id);
    q.exec();
    if (q.next() && q.value(0).toInt() > 0) {
        QMessageBox::warning(this, "校验失败", "该 ID 已存在，不能重复添加。");
        return;
    }

    r.createdAt = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    q.prepare(R"(INSERT INTO Patient
        (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?))");
    q.addBindValue(r.id);
    q.addBindValue(r.idCard);
    q.addBindValue(r.name);
    q.addBindValue(r.sex);
    q.addBindValue(r.dob);
    q.addBindValue(r.height);
    q.addBindValue(r.weight);
    q.addBindValue(r.mobile);
    q.addBindValue(r.age);
    q.addBindValue(r.createdAt);

    if (!q.exec()) {
        QMessageBox::critical(this, "数据库错误", "新增失败：" + q.lastError().text());
        return;
    }

    DbManager::instance().logEvent(m_user, QString("新增患者：%1（%2）").arg(r.name, r.id));
    refreshModel();
}

void PatientPanel::onEdit()
{
    PatientRecord r;
    if (!collectSelected(r))
        return;

    PatientDialog dlg(this, r);
    if (dlg.exec() != QDialog::Accepted)
        return;

    PatientRecord nr = dlg.record();
    if (nr.name.isEmpty()) {
        QMessageBox::warning(this, "校验失败", "姓名为必填项。");
        return;
    }

    QSqlQuery q(DbManager::instance().database());
    q.prepare(R"(UPDATE Patient SET
        ID_CARD=?, NAME=?, SEX=?, DOB=?, HEIGHT=?, WEIGHT=?, MOBILEPHONE=?, AGE=?
        WHERE ID=?)");
    q.addBindValue(nr.idCard);
    q.addBindValue(nr.name);
    q.addBindValue(nr.sex);
    q.addBindValue(nr.dob);
    q.addBindValue(nr.height);
    q.addBindValue(nr.weight);
    q.addBindValue(nr.mobile);
    q.addBindValue(nr.age);
    q.addBindValue(nr.id);

    if (!q.exec()) {
        QMessageBox::critical(this, "数据库错误", "修改失败：" + q.lastError().text());
        return;
    }

    DbManager::instance().logEvent(m_user, QString("修改患者：%1（%2）").arg(nr.name, nr.id));
    refreshModel();
}

void PatientPanel::onDelete()
{
    PatientRecord r;
    if (!collectSelected(r))
        return;

    auto ret = QMessageBox::question(this, "删除确认",
        QString("确定删除患者「%1」（%2）吗？该操作不可恢复。").arg(r.name, r.id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (ret != QMessageBox::Yes)
        return;

    QSqlQuery q(DbManager::instance().database());
    q.prepare("DELETE FROM Patient WHERE ID = ?");
    q.addBindValue(r.id);
    if (!q.exec()) {
        QMessageBox::critical(this, "数据库错误", "删除失败：" + q.lastError().text());
        return;
    }

    DbManager::instance().logEvent(m_user, QString("删除患者：%1（%2）").arg(r.name, r.id));
    refreshModel();
}
