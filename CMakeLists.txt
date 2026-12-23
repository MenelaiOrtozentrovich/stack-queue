cmake_minimum_required(VERSION 3.20)
project(stack-queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_SAMPLES "Build samples" ON)
option(BUILD_TESTS   "Build tests"   ON)

# GoogleTest
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

add_subdirectory("${PROJECT_SOURCE_DIR}/gtests/googletest"
                 EXCLUDE_FROM_ALL)

# Header-only library
add_library(stack-queue INTERFACE)
target_include_directories(stack-queue INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/source
)
target_compile_features(stack-queue INTERFACE cxx_std_17)

# Тесты
if(BUILD_TESTS)
    enable_testing()

    add_executable(tests
        tests/test_main.cpp
        tests/test_stack.cpp
        tests/test_queue.cpp
        tests/test_container.cpp
        tests/test_list.cpp
        tests/test_forward_list.cpp
    )
    target_include_directories(tests PRIVATE
        ${PROJECT_SOURCE_DIR}/gtests/googletest/googletest/include
    )

    target_link_libraries(tests PRIVATE
        stack-queue
        GTest::gtest
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(tests)
endif()

# Примеры
if(BUILD_SAMPLES)
    add_executable(samples
        samples/samples.cpp
    )
    target_link_libraries(samples PRIVATE stack-queue)
endif()

message(STATUS "General configuration for ${PROJECT_NAME}")