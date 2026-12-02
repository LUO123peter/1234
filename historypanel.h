#ifndef HISTORYPANEL_H
#define HISTORYPANEL_H

#include <QWidget>
#include <QTableView>
#include <QSqlQueryModel>

// 操作记录查询面板（选做）：读取 History 表，按时间倒序展示
class HistoryPanel : public QWidget
{
    Q_OBJECT
public:
    explicit HistoryPanel(QWidget *parent = nullptr);

private:
    QSqlQueryModel *m_model;
    QTableView *m_view;

signals:
    void backToHome();
};

#endif // HISTORYPANEL_H
