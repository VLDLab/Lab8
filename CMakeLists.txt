cmake_minimum_required(VERSION 3.16)

project(Lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(Lab8
    src/main.cpp
    src/SportItem.h
    src/SportItem.cpp
    src/WriteOffAct.h
    src/WriteOffAct.cpp
    src/Algorithms.h
    src/Catalog.h
    src/Inventory.h
)

target_include_directories(Lab8 PRIVATE src)

include(FetchContent)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.4.11
    GIT_SHALLOW TRUE
)

set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

FetchContent_MakeAvailable(doctest)

enable_testing()

add_executable(Lab8Tests
    tests/test_templates.cpp
    src/SportItem.cpp
    src/WriteOffAct.cpp
)

target_include_directories(Lab8Tests PRIVATE src)

target_link_libraries(Lab8Tests PRIVATE doctest::doctest)

include(${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake)

doctest_discover_tests(Lab8Tests)