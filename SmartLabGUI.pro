
QT += core gui widgets

CONFIG += c++17

TEMPLATE = app
TARGET = SmartLabGUI

INCLUDEPATH += include

SOURCES += \
    gui/main.cpp \
    gui/mainwindow.cpp \
    src/process_manager.cpp \
    src/cpu_scheduling.cpp \
    src/memory_management.cpp \
    src/deadlock_management.cpp \
    src/dashboard.cpp

HEADERS += \
    gui/mainwindow.h \
    include/common.h \
    include/cpu_scheduling.h \
    include/memory_management.h \
    include/deadlock_management.h \
    include/dashboard.h
