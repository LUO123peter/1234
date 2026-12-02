#include "mainwindow.h"
#include "dbmanager.h"
#include "patientpanel.h"
#include "historypanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QWidget>
#include <QLabel>
#include <QStatusBar>
#include <QPushButton>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QGroupBox>

MainWindow::MainWindow(const QString &user, const QString &fullName, QWidget *parent)
    : QMainWindow(parent), m_user(user), m_fullName(fullName)
{
    setWindowTitle("医院诊疗信息管理系统");
    resize(960, 640);

    m_stack = new QStackedWidget(this);
    setCentralWidget(m_stack);

    buildHomePage();
    buildPatientPage();
    buildDoctorPage();
    buildDepartmentPage();
    buildHistoryPage();

    // 底部开发者信息栏（实验要求：界面某处显示学号与姓名）
    QString devText = QString("开发者：%1（学号：%2）    当前用户：%3")
                          .arg(DEVELOPER_NAME).arg(DEVELOPER_STUDENT_ID).arg(fullName);
    m_devLabel = new QLabel(devText);
    m_devLabel->setAlignment(Qt::AlignCenter);
    statusBar()->addPermanentWidget(m_devLabel);

    m_stack->setCurrentIndex(0);
}

void MainWindow::buildHomePage()
{
    auto *page = new QWidget;
    auto *lay = new QVBoxLayout(page);

    auto *hello = new QLabel(QString("欢迎，%1").arg(m_fullName));
    hello->setAlignment(Qt::AlignCenter);
    QFont f = hello->font(); f.setPointSize(16); hello->setFont(f);

    auto *grid = new QGridLayout;
    QPushButton *btnDept = new QPushButton("科室管理");
    QPushButton *btnDoc = new QPushButton("医生管理");
    QPushButton *btnPatient = new QPushButton("患者管理");
    QPushButton *btnHistory = new QPushButton("操作记录");
    btnDept->setMinimumSize(140, 100);
    btnDoc->setMinimumSize(140, 100);
    btnPatient->setMinimumSize(140, 100);
    btnHistory->setMinimumSize(140, 100);

    grid->addWidget(btnDept, 0, 0);
    grid->addWidget(btnDoc, 0, 1);
    grid->addWidget(btnPatient, 0, 2);
    grid->addWidget(btnHistory, 1, 0);

    lay->addWidget(hello);
    lay->addSpacing(40);
    lay->addLayout(grid);
    lay->addStretch();

    connect(btnPatient, &QPushButton::clicked, this, [this]() { m_stack->setCurrentIndex(1); });
    connect(btnDoc, &QPushButton::clicked, this, [this]() { m_stack->setCurrentIndex(2); });
    connect(btnDept, &QPushButton::clicked, this, [this]() { m_stack->setCurrentIndex(3); });
    connect(btnHistory, &QPushButton::clicked, this, [this]() { m_stack->setCurrentIndex(4); });

    m_stack->addWidget(page);
}

void MainWindow::buildPatientPage()
{
    m_patientPanel = new PatientPanel(m_user, this);
    connect(m_patientPanel, &PatientPanel::backToHome, this, &MainWindow::showHome);
    m_stack->addWidget(m_patientPanel);
}

void MainWindow::buildDoctorPage()
{
    auto *page = new QWidget;
    auto *lay = new QVBoxLayout(page);

    auto *head = new QHBoxLayout;
    auto *back = new QPushButton("返回");
    auto *title = new QLabel("医生管理");
    title->setAlignment(Qt::AlignCenter);
    head->addWidget(back);
    head->addWidget(title, 1);

    auto *view = new QTableView;
    auto *model = new QSqlTableModel(this, DbManager::instance().database());
    model->setTable("Doctor");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "工号");
    model->setHeaderData(2, Qt::Horizontal, "姓名");
    model->setHeaderData(3, Qt::Horizontal, "科室ID");
    view->setModel(model);
    view->resizeColumnsToContents();

    lay->addLayout(head);
    lay->addWidget(view);

    connect(back, &QPushButton::clicked, this, &MainWindow::showHome);
    m_stack->addWidget(page);
}

void MainWindow::buildDepartmentPage()
{
    auto *page = new QWidget;
    auto *lay = new QVBoxLayout(page);

    auto *head = new QHBoxLayout;
    auto *back = new QPushButton("返回");
    auto *title = new QLabel("科室管理");
    title->setAlignment(Qt::AlignCenter);
    head->addWidget(back);
    head->addWidget(title, 1);

    auto *view = new QTableView;
    auto *model = new QSqlTableModel(this, DbManager::instance().database());
    model->setTable("Department");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "科室名称");
    view->setModel(model);
    view->resizeColumnsToContents();

    lay->addLayout(head);
    lay->addWidget(view);

    connect(back, &QPushButton::clicked, this, &MainWindow::showHome);
    m_stack->addWidget(page);
}

void MainWindow::buildHistoryPage()
{
    m_historyPanel = new HistoryPanel(this);
    connect(m_historyPanel, &HistoryPanel::backToHome, this, &MainWindow::showHome);
    m_stack->addWidget(m_historyPanel);
}

void MainWindow::showHome()
{
    m_stack->setCurrentIndex(0);
}
