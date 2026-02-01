cmake_minimum_required(VERSION 4.1.1)
project(scpplox)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
file(GLOB src CONFIGURE_DEPENDS src/*.cpp)

add_executable(${PROJECT_NAME} ${src})
