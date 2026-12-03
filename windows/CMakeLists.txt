enable_testing()
add_executable(test_keys test_keys.cpp keys.cpp)
target_link_libraries(test_keys uzcore)
target_compile_options(test_keys PRIVATE -UNDEBUG)
