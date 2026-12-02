#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>

class PatientPanel;
class HistoryPanel;

// 开发者信息（实验要求：界面某处显示学号与姓名）
#define DEVELOPER_STUDENT_ID "2024414290427"
#define DEVELOPER_NAME "罗智超"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(const QString &user, const QString &fullName, QWidget *parent = nullptr);

private slots:
    void showHome();

private:
    void buildHomePage();
    void buildPatientPage();
    void buildDoctorPage();
    void buildDepartmentPage();
    void buildHistoryPage();

    QStackedWidget *m_stack;
    PatientPanel *m_patientPanel;
    HistoryPanel *m_historyPanel;
    QString m_user;
    QString m_fullName;
    QLabel *m_devLabel;
};

#endif // MAINWINDOW_H
