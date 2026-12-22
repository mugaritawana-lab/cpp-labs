include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(lab4_tests Lab4Tests.cpp)
target_link_libraries(lab4_tests PRIVATE lab4 GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab4_tests)
