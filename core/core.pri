# Included from the Cascades app (.pro) so the BB10 build compiles the same core sources.
# Keep in sync with core/CMakeLists.txt.
INCLUDEPATH += $$PWD/include
HEADERS += $$files($$PWD/include/loyalty/*.h)
SOURCES += $$files($$PWD/src/*.cpp)
