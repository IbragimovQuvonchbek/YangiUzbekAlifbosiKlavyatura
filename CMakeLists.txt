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

if(WIN32)
    add_compile_definitions(_WIN32_WINNT=0x0601 WINVER=0x0601 UNICODE _UNICODE)
    add_subdirectory(windows)
    return()
endif()

# Linux IBus moduli. Sarlavhalar scripts/setup-deps.sh bilan .deps/ ga tayyorlanadi;
# kutubxonalar tizimda o'rnatilganlari.
set(DEPS ${CMAKE_SOURCE_DIR}/.deps/root/usr)
set(SYSLIB /usr/lib/x86_64-linux-gnu)
if(EXISTS ${DEPS}/include/ibus-1.0/ibus.h)
    add_executable(ibus-engine-uzbek-new linux/main.cpp linux/engine.cpp)
    target_include_directories(ibus-engine-uzbek-new SYSTEM PRIVATE
        ${DEPS}/include/ibus-1.0 ${DEPS}/include/glib-2.0
        ${DEPS}/lib/x86_64-linux-gnu/glib-2.0/include)
    # Tizimdagi GLib eskiroq bo'lishi mumkin, yangi funksiyalar ishlatilmasin.
    target_compile_definitions(ibus-engine-uzbek-new PRIVATE
        GLIB_VERSION_MIN_REQUIRED=GLIB_VERSION_2_80 GLIB_VERSION_MAX_ALLOWED=GLIB_VERSION_2_80)
    target_link_libraries(ibus-engine-uzbek-new uzcore
        ${SYSLIB}/libibus-1.0.so.5 ${SYSLIB}/libgio-2.0.so.0
        ${SYSLIB}/libgobject-2.0.so.0 ${SYSLIB}/libglib-2.0.so.0)

    add_executable(test_policy linux/test_policy.cpp)
    target_include_directories(test_policy SYSTEM PRIVATE
        ${DEPS}/include/ibus-1.0 ${DEPS}/include/glib-2.0
        ${DEPS}/lib/x86_64-linux-gnu/glib-2.0/include)
    target_compile_options(test_policy PRIVATE -UNDEBUG)
    add_test(NAME policy COMMAND test_policy)
else()
    message(WARNING "IBus sarlavhalari yo'q: avval scripts/setup-deps.sh ni ishga tushiring")
endif()
