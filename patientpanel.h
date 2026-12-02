#ifndef PATIENTPANEL_H
#define PATIENTPANEL_H

#include <QWidget>
#include <QSqlTableModel>
#include <QTableView>
#include <QLineEdit>
#include <QPushButton>

struct PatientRecord {
    QString id;
    QString idCard;
    QString name;
    int sex = 1;          // 1 男 0 女
    QString dob;
    double height = 0;
    double weight = 0;
    QString mobile;
    int age = 0;
    QString createdAt;
};

class PatientPanel : public QWidget
{
    Q_OBJECT
public:
    explicit PatientPanel(const QString &user, QWidget *parent = nullptr);

signals:
    void backToHome();

private slots:
    void onSearch();
    void onAdd();
    void onEdit();
    void onDelete();
    void refreshModel();

private:
    void setupModel();
    bool collectSelected(PatientRecord &rec);

    QSqlTableModel *m_model;
    QTableView *m_view;
    QLineEdit *m_editSearch;
    QPushButton *m_btnSearch;
    QPushButton *m_btnAdd;
    QPushButton *m_btnDel;
    QPushButton *m_btnEdit;
    QString m_user;
};

#endif // PATIENTPANEL_H
