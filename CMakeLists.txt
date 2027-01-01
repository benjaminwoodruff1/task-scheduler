# Minimum cmake version specification
cmake_minimum_required(VERSION 3.24.0)

# Set the project name and version
project(task_scheduler VERSION 1.0.0 LANGUAGES CXX)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

add_executable(scheduler_bin src/main.cpp)
add_executable(complexity_bin bench/complexity.cpp)

# Assert that Google Test is installed
find_package(GTest REQUIRED)

add_executable(GTest_unittests_bin tests/GTests.cpp)

target_link_libraries(GTest_unittests_bin PUBLIC gtest gtest_main pthread)
