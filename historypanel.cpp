#include "historypanel.h"
#include "dbmanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSqlQuery>
#include <utility>

HistoryPanel::HistoryPanel(QWidget *parent)
    : QWidget(parent)
{
    auto *lay = new QVBoxLayout(this);

    auto *head = new QHBoxLayout;
    auto *back = new QPushButton("返回");
    auto *title = new QLabel("操作记录");
    title->setAlignment(Qt::AlignCenter);
    head->addWidget(back);
    head->addWidget(title, 1);

    m_view = new QTableView;
    m_model = new QSqlQueryModel(this);
    QSqlQuery q(DbManager::instance().database());
    q.exec(R"(SELECT h.ID, u.FULLNAME, h.EVENT, h.TIMESTAMP
              FROM History h LEFT JOIN User u ON h.USER_ID = u.USERNAME
              ORDER BY h.ID DESC)");
    m_model->setQuery(std::move(q));
    m_model->setHeaderData(0, Qt::Horizontal, "编号");
    m_model->setHeaderData(1, Qt::Horizontal, "操作人");
    m_model->setHeaderData(2, Qt::Horizontal, "操作内容");
    m_model->setHeaderData(3, Qt::Horizontal, "时间");
    m_view->setModel(m_model);
    m_view->resizeColumnsToContents();

    lay->addLayout(head);
    lay->addWidget(m_view);

    connect(back, &QPushButton::clicked, this, [this]() { emit backToHome(); });
}
