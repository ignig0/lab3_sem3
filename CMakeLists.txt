cmake_minimum_required(VERSION 3.14)
project(TSP_MultiCriteria)

set(CMAKE_C_COMPILER "E:/CodeBlocks/MinGW/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "E:/CodeBlocks/MinGW/bin/g++.exe")
set(CMAKE_MAKE_PROGRAM "E:/CodeBlocks/MinGW/bin/mingw32-make.exe")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG_MEMORY -g")

if(NOT EXISTS ${CMAKE_SOURCE_DIR}/googletest/CMakeLists.txt)
    message(STATUS "Downloading Google Test...")
    find_package(Git REQUIRED)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} clone https://github.com/google/googletest.git
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE result
    )
    if(NOT result EQUAL "0")
        message(FATAL_ERROR "Failed to download Google Test")
    endif()
endif()

add_subdirectory(googletest)

add_executable(tsp_solver
    src/main.cpp
)

target_include_directories(tsp_solver PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/sequences
)

add_executable(tsp_tests
    src/google_tests.cpp
)

target_include_directories(tsp_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/sequences
)

target_link_libraries(tsp_tests PRIVATE gtest_main)

enable_testing()
add_test(NAME TSPTests COMMAND tsp_tests)
