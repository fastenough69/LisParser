cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

set(PROJ_NAME Parser)
project(${PROJ_NAME})

add_executable(${PROJ_NAME} src/main.cpp)

include_directories(external/htmlparser)