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
)

target_include_directories(Lab8 PRIVATE src)