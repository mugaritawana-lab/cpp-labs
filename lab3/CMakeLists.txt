cmake_minimum_required(VERSION 3.20)

project(StudentInformationSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()
option(ENABLE_COVERAGE "Enable GCC coverage reporting" OFF)
if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()


add_library(student_information_system
    src/StudentInformationSystem.cpp
)

target_include_directories(student_information_system
    PUBLIC include
)

add_executable(student_information_cli
    src/main.cpp
)

target_link_libraries(student_information_cli
    PRIVATE student_information_system
)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(student_information_tests
    tests/StudentInformationSystemTests.cpp
)

target_link_libraries(student_information_tests
    PRIVATE student_information_system GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(student_information_tests DISCOVERY_TIMEOUT 60)
