cmake_minimum_required(VERSION 3.20)
project(Lab4_GenericProgramming LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

include(CTest)
enable_testing()

add_library(lab4
    src/Sorting.cpp
    src/OrderedGraph.cpp
)
target_include_directories(lab4 PUBLIC include)

add_executable(lab4_cli src/main.cpp)
target_link_libraries(lab4_cli PRIVATE lab4)

add_subdirectory(tests)

