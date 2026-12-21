cmake_minimum_required(VERSION 3.20)
project(polyclinic_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.18.3
)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

FetchContent_MakeAvailable(httplib json)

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
target_link_libraries(app PRIVATE httplib::httplib nlohmann_json::nlohmann_json)

if(WIN32)
    target_link_libraries(app PRIVATE ws2_32)
endif()