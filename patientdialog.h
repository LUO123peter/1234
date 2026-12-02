#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include "patientpanel.h"

// 新增 / 修改患者信息对话框
class PatientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientDialog(QWidget *parent = nullptr, const PatientRecord &rec = PatientRecord());

    PatientRecord record() const;

private:
    QLineEdit *m_editId;
    QLineEdit *m_editIdCard;
    QLineEdit *m_editName;
    QComboBox *m_comboSex;
    QDateEdit *m_editDob;
    QDoubleSpinBox *m_spinHeight;
    QDoubleSpinBox *m_spinWeight;
    QLineEdit *m_editMobile;
    QSpinBox *m_spinAge;
    bool m_isEdit;
};

#endif // PATIENTDIALOG_H
