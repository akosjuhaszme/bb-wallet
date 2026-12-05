APP_NAME = wallet10
TARGET = wallet10

CONFIG += qt warn_on cascades10
QMAKE_CXXFLAGS += -std=gnu++11

SOURCES += \
    src/main.cpp \
    src/applicationui.cpp

HEADERS += \
    src/applicationui.h

OTHER_FILES += \
    bar-descriptor.xml \
    assets/main.qml

include(../core/core.pri)
