cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

set(PROJ_NAME Parser)
project(${PROJ_NAME})

add_executable(${PROJ_NAME} src/main.cpp
							src/ParseAvitoHtml/ParseHtmlAdds.cpp
							src/ParseAvitoHtml/ParseHtmlAdds.hpp
							src/Request/AvitoRequest.cpp
							src/Request/AvitoRequest.hpp)

find_package(Boost REQUIRED)
find_package(OpenSSL REQUIRED)

add_subdirectory(external/json)

include_directories(external/htmlparser)
add_subdirectory(external/htmlparser)

target_link_libraries(${PROJ_NAME} PRIVATE Boost::headers htmlparser OpenSSL::SSL OpenSSL::Crypto nlohmann_json::nlohmann_json)
