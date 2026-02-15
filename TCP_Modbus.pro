#-------------------------------------------------
#
# Project created by QtCreator 2025-11-19T16:12:06
#
#-------------------------------------------------

QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = TCP_Modbus
TEMPLATE = app


SOURCES += main.cpp\
        widget.cpp \
    server.cpp

HEADERS  += widget.h \
    server.h

FORMS    += widget.ui
