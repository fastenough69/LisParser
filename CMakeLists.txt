cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

set(PROJ_NAME Parser)
project(${PROJ_NAME})

add_executable(${PROJ_NAME} src/main.cpp)

find_package(Boost REQUIRED)

include_directories(external/htmlparser)
add_subdirectory(external/htmlparser)

target_link_libraries(${PROJ_NAME} PRIVATE Boost::headers htmlparser)
