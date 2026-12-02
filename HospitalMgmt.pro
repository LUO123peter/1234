QT       += core gui sql widgets

CONFIG   += c++17
TARGET    = HospitalMgmt
TEMPLATE  = app
DESTDIR   = $$PWD/build

SOURCES += \
    main.cpp \
    dbmanager.cpp \
    logindialog.cpp \
    mainwindow.cpp \
    patientpanel.cpp \
    patientdialog.cpp \
    historypanel.cpp

HEADERS += \
    dbmanager.h \
    logindialog.h \
    mainwindow.h \
    patientpanel.h \
    patientdialog.h \
    historypanel.h
