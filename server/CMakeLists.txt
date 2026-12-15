cmake_minimum_required(VERSION 3.20)
project(polyclinic_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    src/medical_staff.cpp
    src/main.cpp
)

target_include_directories(app PRIVATE include)
