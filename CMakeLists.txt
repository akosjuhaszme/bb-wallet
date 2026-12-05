# Desktop build of the platform-independent core + unit tests.
# The BB10 app itself is built with the BlackBerry 10 Native SDK (qmake, see app/).
cmake_minimum_required(VERSION 3.10)
project(bb_wallet C CXX)

# BB10 NDK 10.3 ships GCC 4.8 (qcc): stay on C++11 and avoid newer library features.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -pedantic -Werror)
endif()

enable_testing()
add_subdirectory(core)
add_subdirectory(tests)
