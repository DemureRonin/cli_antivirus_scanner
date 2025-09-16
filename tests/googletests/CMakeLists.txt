cmake_minimum_required(VERSION 3.14)
project(scanner_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../googletest googletest-build)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../src/scanner_api")

add_executable(cli_scanner_tests
    main.cpp
    test_args_parser.cpp
    test_csv_parser.cpp
    test_directory_scan.cpp
    ${SRC_DIR}/quick_digest/quickdigest5.cpp
    ${SRC_DIR}/directory_scanner.cpp
)

target_include_directories(cli_scanner_tests PRIVATE
    ${SRC_DIR}/quick_digest   
    ${SRC_DIR}               
)

target_link_libraries(cli_scanner_tests PRIVATE gtest_main)

enable_testing()
add_test(NAME CLI_Parser_Tests COMMAND cli_scanner_tests)