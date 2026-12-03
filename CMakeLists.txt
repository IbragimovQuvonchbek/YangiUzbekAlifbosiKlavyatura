cmake_minimum_required(VERSION 3.20)
project(uzbek_new CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_library(uzcore STATIC core/uzcore.cpp)
target_include_directories(uzcore PUBLIC core)

enable_testing()
add_executable(test_uzcore core/test_uzcore.cpp)
target_link_libraries(test_uzcore uzcore)
target_compile_options(test_uzcore PRIVATE -UNDEBUG)
add_test(NAME uzcore COMMAND test_uzcore)
