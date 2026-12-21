foreach(test load parse_types registry)
    add_executable(${test} ${test}.cpp)
    add_test(NAME ${test} COMMAND ${test})
    target_link_libraries(
        ${test}
        PRIVATE ${PROJECT_NAME}::${PROJECT_NAME} doctest::doctest
    )
    target_compile_definitions(
        ${test}
        PRIVATE TEST_FILES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/files"
    )
endforeach()

# Building models, on example-robot-data's panda.
add_library(test_robot STATIC robot.cpp)
# As src/build/actuation.cpp, for ActuationModelFloatingBase.
set_source_files_properties(robot.cpp PROPERTIES COMPILE_DEFINITIONS NDEBUG)
target_link_libraries(
    test_robot
    PUBLIC
        ${PROJECT_NAME}::${PROJECT_NAME}
        example-robot-data::example-robot-data
)
foreach(test build build_types)
    add_executable(${test} ${test}.cpp)
    add_test(NAME ${test} COMMAND ${test})
    target_link_libraries(${test} PRIVATE test_robot doctest::doctest)
    target_compile_definitions(
        ${test}
        PRIVATE TEST_FILES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/files"
    )
endforeach()

# A library adding its own residual and dynamics, as downstream projects do.
add_library(
    downstream
    STATIC
    downstream/com_position.cpp
    downstream/differential_free_fwd.cpp
)
crocoddyl_toml_add_types(downstream FAMILY residual SCHEMAS
    downstream/residual/com_position.schema.json
)
crocoddyl_toml_add_types(downstream FAMILY dynamics SCHEMAS
    downstream/dynamics/differential_free_fwd.schema.json
)
get_target_property(
    DOWNSTREAM_EDITOR_SCHEMA
    downstream
    CROCODDYL_TOML_EDITOR_SCHEMA
)
add_executable(downstream_types downstream.cpp)
add_test(NAME downstream_types COMMAND downstream_types)
target_link_libraries(
    downstream_types
    PRIVATE downstream test_robot doctest::doctest
)
target_compile_definitions(
    downstream_types
    PRIVATE
        TEST_FILES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/files"
        DOWNSTREAM_EDITOR_SCHEMA="${DOWNSTREAM_EDITOR_SCHEMA}"
)

# The generator alone, on sample schemas, and its determinism.
add_test(
    NAME generator
    COMMAND
        ${Python3_EXECUTABLE} -m unittest discover -v -s
        ${CMAKE_CURRENT_SOURCE_DIR}/generator
)

# crocoddyl_toml_add_types rejects a family that is not one of the fixed ones.
add_test(
    NAME cmake_rejects_unknown_family
    COMMAND
        ${CMAKE_COMMAND} -P
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/unknown_family.cmake
)
set_tests_properties(
    cmake_rejects_unknown_family
    PROPERTIES
        PASS_REGULAR_EXPRESSION
            "crocoddyl_toml_add_types: unknown family \"friction\""
)

# The editor schema accepts the test files and rejects an unknown key, as
# taplo (Even Better TOML) reads it.
find_program(TAPLO taplo)
if(TAPLO)
    set(schema "file://${CROCODDYL_TOML_EDITOR_SCHEMA}")
    add_test(
        NAME taplo_accepts_test_files
        COMMAND
            ${TAPLO} check --schema ${schema}
            ${CMAKE_CURRENT_SOURCE_DIR}/files/goal.toml
            ${CMAKE_CURRENT_SOURCE_DIR}/files/all_keys.toml
    )
    add_test(
        NAME taplo_rejects_unknown_key
        COMMAND
            ${TAPLO} check --schema ${schema}
            ${CMAKE_CURRENT_SOURCE_DIR}/files/unknown_key.toml
    )
    # Rejected at the misspelt key, not for another reason.
    set_tests_properties(
        taplo_rejects_unknown_key
        PROPERTIES PASS_REGULAR_EXPRESSION "unknown_key\\.toml:10:39"
    )
    add_test(
        NAME taplo_accepts_downstream_types
        COMMAND
            ${TAPLO} check --schema "file://${DOWNSTREAM_EDITOR_SCHEMA}"
            ${CMAKE_CURRENT_SOURCE_DIR}/files/downstream.toml
    )
    # The lower bounds: weight, weights' items, count and dt, in this order.
    add_test(
        NAME taplo_rejects_below_minimum
        COMMAND
            ${TAPLO} check --schema ${schema}
            ${CMAKE_CURRENT_SOURCE_DIR}/files/below_minimum.toml
    )
    set_tests_properties(
        taplo_rejects_below_minimum
        PROPERTIES
            PASS_REGULAR_EXPRESSION
                "toml:10:10.*less than the minimum of 0.*toml:12:14.*toml:15:32.*less than the minimum of 1.*toml:15:40.*less than or equal to the minimum of 0"
    )
else()
    message(STATUS "taplo not found: the editor schema is not checked")
endif()
