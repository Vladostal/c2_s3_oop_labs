add_library(lab4_core STATIC src/transport.cpp src/car.cpp src/train.cpp src/plane.cpp src/fleet.cpp)
target_include_directories(lab4_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
lab_warnings(lab4_core)

add_executable(lab4 src/main.cpp)
target_link_libraries(lab4 PRIVATE lab4_core)
lab_warnings(lab4)

add_executable(lab4_tests tests/tests.cpp)
target_link_libraries(lab4_tests PRIVATE lab4_core GTest::gtest_main)
lab_warnings(lab4_tests)
gtest_discover_tests(lab4_tests)
