cmake_minimum_required(VERSION 3.16)
project(sensor_qt LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(qt qt.cpp)
target_compile_features(qt PRIVATE cxx_std_17)
target_include_directories(qt PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../include")
target_link_libraries(qt PRIVATE Qt6::Widgets)