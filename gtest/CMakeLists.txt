# Google Test for CppTrader

# CMake minimum version
cmake_minimum_required(VERSION 3.20)

# Project name
project(cpptrader-gtest)

# Include main project directory
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/../include")

# Include Google Test directory
add_subdirectory(googletest)
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/googletest/googletest/include")

# Source files
set(SOURCE_FILES
    test_order_book.cpp
)

# Create executable
add_executable(cpptrader-gtest ${SOURCE_FILES})

# Set compiler features and warnings
set_property(TARGET cpptrader-gtest PROPERTY CXX_STANDARD 17)
set_property(TARGET cpptrader-gtest PROPERTY CXX_STANDARD_REQUIRED ON)

# Link libraries
target_link_libraries(cpptrader-gtest cpptrader gtest gtest_main)

# Set output directory
set_target_properties(cpptrader-gtest PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../bin"
)

# Add test to CTest
enable_testing()
add_test(NAME cpptrader-gtest COMMAND cpptrader-gtest)
