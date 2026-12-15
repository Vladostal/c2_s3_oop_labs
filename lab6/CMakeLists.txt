add_library(lab6_core STATIC src/records.cpp src/criterion.cpp src/library.cpp src/menu.cpp)
target_include_directories(lab6_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
lab_warnings(lab6_core)

add_executable(lab6 src/main.cpp)
target_link_libraries(lab6 PRIVATE lab6_core)
lab_warnings(lab6)

add_executable(lab6_tests tests/tests.cpp)
target_link_libraries(lab6_tests PRIVATE lab6_core GTest::gtest_main)
lab_warnings(lab6_tests)
gtest_discover_tests(lab6_tests)
