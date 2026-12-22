# CMakeLists.txt — the SAME library + tests, built with CMake.
#
# [DOĞRULANMADI — kurulu değil] CMake is not installed in this environment, so
# this file is shown as a correct, idiomatic artifact but was NOT executed here.
# The Makefile (verified) and this file express the same build; CMake adds
# generator abstraction (Make/Ninja/IDE), find_package, and install rules.
#
# Configure + build + test (on a machine with cmake):
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
#   cmake --build build
#   ctest --test-dir build --output-on-failure

cmake_minimum_required(VERSION 3.16)
project(strutil LANGUAGES C VERSION 1.0.0)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(strutil STATIC strutil.c)
target_include_directories(strutil PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(strutil PRIVATE
    -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion)

enable_testing()
add_executable(test_strutil test_strutil.c)
target_link_libraries(test_strutil PRIVATE strutil)
add_test(NAME unit COMMAND test_strutil)

# A sanitizer build variant (opt-in):
#   cmake -S . -B build-asan -DCMAKE_C_FLAGS="-fsanitize=address,undefined"
