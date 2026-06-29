cmake_minimum_required(VERSION 3.20)

project(task-monitor)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(task-monitor
    src/main.cpp
    src/core/Task.cpp
    src/core/TaskManager.cpp
    src/core/TaskEvent.cpp
    src/http/TaskRoutes.cpp
)

find_package(Crow CONFIG REQUIRED)

target_compile_definitions(task-monitor PRIVATE _WIN32_WINNT=0x0A00)

target_link_libraries(task-monitor PRIVATE
    Crow::Crow
)

target_include_directories(task-monitor PRIVATE
    src
)