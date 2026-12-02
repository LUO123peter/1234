#include "patientdialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QDate>
#include <QLabel>

PatientDialog::PatientDialog(QWidget *parent, const PatientRecord &rec)
    : QDialog(parent), m_isEdit(!rec.id.isEmpty())
{
    setWindowTitle(m_isEdit ? "编辑患者信息" : "新增患者信息");
    setMinimumWidth(340);

    m_editId = new QLineEdit(rec.id);
    m_editIdCard = new QLineEdit(rec.idCard);
    m_editName = new QLineEdit(rec.name);

    m_comboSex = new QComboBox;
    m_comboSex->addItem("男", 1);
    m_comboSex->addItem("女", 0);
    m_comboSex->setCurrentIndex(rec.sex == 0 ? 1 : 0);

    m_editDob = new QDateEdit(QDate::fromString(rec.dob, "yyyy-MM-dd"));
    if (!m_editDob->date().isValid())
        m_editDob->setDate(QDate(2000, 1, 1));
    m_editDob->setDisplayFormat("yyyy-MM-dd");

    m_spinHeight = new QDoubleSpinBox;
    m_spinHeight->setRange(0, 300);
    m_spinHeight->setValue(rec.height);

    m_spinWeight = new QDoubleSpinBox;
    m_spinWeight->setRange(0, 300);
    m_spinWeight->setValue(rec.weight);

    m_editMobile = new QLineEdit(rec.mobile);
    m_spinAge = new QSpinBox;
    m_spinAge->setRange(0, 150);
    m_spinAge->setValue(rec.age);

    if (m_isEdit)
        m_editId->setEnabled(false);   // 主键不允许在编辑时改动

    auto *form = new QFormLayout;
    form->addRow("ID：", m_editId);
    form->addRow("姓名：", m_editName);
    form->addRow("身份证：", m_editIdCard);
    form->addRow("性别：", m_comboSex);
    form->addRow("出生日期：", m_editDob);
    form->addRow("身高：", m_spinHeight);
    form->addRow("体重：", m_spinWeight);
    form->addRow("手机号：", m_editMobile);
    form->addRow("年龄：", m_spinAge);

    auto *btns = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    connect(btns, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *lay = new QVBoxLayout(this);
    lay->addLayout(form);
    lay->addWidget(btns);
}

PatientRecord PatientDialog::record() const
{
    PatientRecord r;
    r.id = m_editId->text().trimmed();
    r.idCard = m_editIdCard->text().trimmed();
    r.name = m_editName->text().trimmed();
    r.sex = m_comboSex->currentData().toInt();
    r.dob = m_editDob->date().toString("yyyy-MM-dd");
    r.height = m_spinHeight->value();
    r.weight = m_spinWeight->value();
    r.mobile = m_editMobile->text().trimmed();
    r.age = m_spinAge->value();
    return r;
}
