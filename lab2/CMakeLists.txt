
cmake_minimum_required(VERSION 3.20)

project(AutoRepairShop VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Main library
add_library(auto_repair_shop
    src/AutoRepairShop.cpp
)

target_include_directories(auto_repair_shop PUBLIC include)

# Console application
add_executable(auto_repair_cli
    src/main.cpp
)

target_link_libraries(auto_repair_cli PRIVATE auto_repair_shop)

# GoogleTest
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Unit tests
add_executable(auto_repair_tests
    tests/AutoRepairShopTests.cpp
)

target_link_libraries(auto_repair_tests
    PRIVATE auto_repair_shop GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(auto_repair_tests)
