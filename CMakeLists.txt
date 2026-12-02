cmake_minimum_required(VERSION 3.25)

project(hello_fea
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCASCADE REQUIRED)

add_subdirectory(
    src/geometry
    ${CMAKE_BINARY_DIR}/geometry
)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    add_subdirectory(tests)
endif()
