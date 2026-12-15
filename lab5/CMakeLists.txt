add_library(lab5_core STATIC src/station.cpp src/line_selector.cpp src/all_selector.cpp src/selection.cpp src/station_tree.cpp)
target_include_directories(lab5_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
lab_warnings(lab5_core)

add_executable(lab5 src/main.cpp)
target_link_libraries(lab5 PRIVATE lab5_core)
lab_warnings(lab5)

add_executable(lab5_tests tests/tests.cpp)
target_link_libraries(lab5_tests PRIVATE lab5_core GTest::gtest_main)
lab_warnings(lab5_tests)
gtest_discover_tests(lab5_tests)
