cmake_minimum_required(VERSION 3.20)
project(polyclinic_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    src/medical_staff.cpp
    src/patient.cpp
    src/appointment.cpp
    src/in_memory_repositories.cpp
    src/audit_logger.cpp
    src/polyclinic_service.cpp
    src/main.cpp
)

target_include_directories(app PRIVATE include)
