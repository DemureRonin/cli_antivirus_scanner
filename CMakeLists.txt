cmake_minimum_required(VERSION 3.10)
project(scanner_cli LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    add_compile_options(/W4 /WX /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

file(GLOB SCANNER_API_SRC CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/scanner_api/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/scanner_api/quick_digest/*.cpp
)

add_library(scanner_api SHARED ${SCANNER_API_SRC})

target_include_directories(scanner_api PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/scanner_api
    ${CMAKE_CURRENT_SOURCE_DIR}/src/scanner_api/quick_digest
)

add_executable(scanner_cli src/main.cpp)

target_link_libraries(scanner_cli PRIVATE scanner_api)



