add_executable(cantilever_geometry
    cantilever.cpp
    step.cpp
    main.cpp
)

target_link_libraries(cantilever_geometry
    PRIVATE
        ${OpenCASCADE_LIBRARIES}
)

target_include_directories(cantilever_geometry
    PRIVATE
        ${OpenCASCADE_INCLUDE_DIR}
)

set(CANTILEVER_STEP
    "${CMAKE_CURRENT_BINARY_DIR}/cantilever.step"
)

add_custom_command(
    OUTPUT "${CANTILEVER_STEP}"

    COMMAND
        $<TARGET_FILE:cantilever_geometry>
        "${CANTILEVER_STEP}"

    DEPENDS
        cantilever_geometry

    COMMENT "Generating cantilever STEP geometry"
    VERBATIM
)

add_custom_target(cantilever_step
    DEPENDS "${CANTILEVER_STEP}"
)
