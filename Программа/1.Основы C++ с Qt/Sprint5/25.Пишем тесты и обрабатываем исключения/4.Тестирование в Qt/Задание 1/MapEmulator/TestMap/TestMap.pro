QT += testlib gui widgets
CONFIG += c++20
CONFIG += qt warn_on depend_includepath testcase

TEMPLATE = app

# deployment rules
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

MAP_PATH = ../submission

SOURCES += \
    tst_testmap.cpp \
    $$MAP_PATH/mainwindow.cpp

INCLUDEPATH += $$MAP_PATH

HEADERS +=  \
    $$MAP_PATH/mainwindow.h

FORMS +=  \
    $$MAP_PATH/mainwindow.ui