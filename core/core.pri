# Included from the Cascades app (.pro) so the BB10 build compiles the same core sources.
# Keep in sync with core/CMakeLists.txt.
INCLUDEPATH += $$PWD/include
INCLUDEPATH += $$PWD/../third_party/qrcodegen
HEADERS += $$files($$PWD/include/wallet/*.h)
HEADERS += $$PWD/../third_party/qrcodegen/qrcodegen.h
SOURCES += $$files($$PWD/src/*.cpp)
SOURCES += $$PWD/../third_party/qrcodegen/qrcodegen.c
