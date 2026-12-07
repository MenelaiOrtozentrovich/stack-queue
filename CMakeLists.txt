cmake_minimum_required(VERSION 3.20)

project(stack-queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Library (header-only) ---
add_library(stack-queue INTERFACE)
target_include_directories(stack-queue INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --- GoogleTest ---
option(BUILD_GTEST OFF)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

add_subdirectory(gtests/googletest)

# --- Tests ---
enable_testing()

add_executable(tests
    tests/test_main.cpp
    tests/test_stack.cpp
    tests/test_queue.cpp
)
target_link_libraries(tests PRIVATE
    stack-queue
    gtest
    gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)

# --- Samples ---
add_executable(samples
    samples/samples.cpp
)
target_link_libraries(samples PRIVATE
    stack-queue
)
