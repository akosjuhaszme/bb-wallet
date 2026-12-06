# SPDX-License-Identifier: MIT
# CMake build of the BB10 app with the community Docker toolchain
# (ghcr.io/xiazy/blackberry10-toolchain: Clang + Qt 4.8.6 / Cascades, packs unsigned dev .bar).
# Used by CI; Momentics users keep using wallet10.pro. Keep the source lists of both in sync.
cmake_minimum_required(VERSION 3.20)
project(wallet10 LANGUAGES C CXX)

# Same language level as the BB10 NDK (GCC 4.8) so code stays buildable with Momentics.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/arm/o.le-v7-g")

include(BB10Qt4)

set(WALLET_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
find_program(LRELEASE_EXECUTABLE NAMES lrelease lrelease-qt5 REQUIRED)
set(TRANSLATION_QM "${CMAKE_CURRENT_BINARY_DIR}/translations/wallet10_hu.qm")
add_custom_command(
    OUTPUT "${TRANSLATION_QM}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/translations"
    COMMAND "${LRELEASE_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/translations/wallet10_hu.ts"
            -qm "${TRANSLATION_QM}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/translations/wallet10_hu.ts"
    VERBATIM
)
add_custom_target(wallet10_translations ALL DEPENDS "${TRANSLATION_QM}")

file(GLOB WALLET_CORE_SOURCES CONFIGURE_DEPENDS "${WALLET_ROOT}/core/src/*.cpp")

qt4_wrap_cpp(MOC_SOURCES src/applicationui.h src/CardController.h src/BarcodeImage.h)

add_executable(wallet10
    src/main.cpp
    src/applicationui.cpp
    src/CardController.cpp
    src/SqlCardRepository.cpp
    src/SqlCardRepository.h
    src/SqlCardRepositoryMapping.h
    src/BarcodeImage.cpp
    ${WALLET_CORE_SOURCES}
    "${WALLET_ROOT}/third_party/qrcodegen/qrcodegen.c"
    ${MOC_SOURCES}
)
add_dependencies(wallet10 wallet10_translations)

target_include_directories(wallet10 PRIVATE
    src
    "${WALLET_ROOT}/core/include"
    "${WALLET_ROOT}/third_party/qrcodegen"
)

target_link_libraries(wallet10 PRIVATE
    bbcascades
    bbcascadesmultimedia
    bbcascadespickers
    camapi
    bbsystem
    bb
    QtDeclarative
    QtScript
    QtSvg
    QtSql
    sqlite3
    z
    QtXmlPatterns
    QtGui
    QtNetwork
    socket
    QtCore
)
