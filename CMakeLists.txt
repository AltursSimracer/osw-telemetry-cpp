cmake_minimum_required(VERSION 3.16)
project(osw_telemetry_cpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(osw_telemetry INTERFACE)
target_include_directories(osw_telemetry INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(osw_live_monitor examples/live_monitor.cpp)
target_link_libraries(osw_live_monitor PRIVATE osw_telemetry)
