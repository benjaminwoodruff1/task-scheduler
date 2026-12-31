# Minimum cmake version specification
cmake_minimum_required(VERSION 3.24.0)

# Set the project name and version
project(task_scheduler VERSION 1.0.0 LANGUAGES CXX)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(scheduler src/main.cpp)
