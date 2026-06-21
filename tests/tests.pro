QT += testlib network serialport
QT -= gui

CONFIG += qt console warn_on testcase
CONFIG -= app_bundle
CONFIG += c++11

TEMPLATE = app
TARGET = flipper_tests

include(../qflipper_common.pri)

INCLUDEPATH += $$PWD/../backend \
               $$PWD/../dfu \
               $$PWD/../plugins/protobufinterface \
               $$PWD

SOURCES += \
    main.cpp \
    ../backend/versioninfo.cpp \
    ../backend/filenode.cpp \
    ../backend/regioninfo.cpp \
    ../backend/flipperupdates.cpp \
    ../dfu/dfumemorylayout.cpp \
    ../dfu/debug.cpp \
    ../backend/flipperzero/factoryinfo.cpp

HEADERS += \
    tst_versioninfo.h \
    tst_filenode.h \
    tst_regioninfo.h \
    tst_flipperupdates.h \
    tst_dfumemorylayout.h \
    tst_factoryinfo.h \
    ../backend/versioninfo.h \
    ../backend/filenode.h \
    ../backend/regioninfo.h \
    ../backend/flipperupdates.h \
    ../dfu/dfumemorylayout.h \
    ../dfu/debug.h \
    ../backend/flipperzero/factoryinfo.h \
    ../backend/flipperzero/devicecolor.h \
    ../backend/flipperzero/deviceregion.h
