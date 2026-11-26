cmake_minimum_required(VERSION 3.10)
project(The_Last_Train CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB CORE_SOURCES "src/core/*.cpp")
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/core/test.cpp")

add_executable(last_train ${CORE_SOURCES})
