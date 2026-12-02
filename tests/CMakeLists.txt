add_executable(cantilever_test
    geometry/cantilever_test.cpp
    ../src/geometry/cantilever.cpp
)

target_link_libraries(cantilever_test
    PRIVATE
        GTest::gtest_main
        ${OpenCASCADE_LIBRARIES}
)

target_include_directories(cantilever_test
    PRIVATE
        ${OpenCASCADE_INCLUDE_DIR}
        ${PROJECT_SOURCE_DIR}/src/geometry
)

include(GoogleTest)
gtest_discover_tests(cantilever_test)
