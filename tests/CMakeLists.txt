find_package(doctest REQUIRED)

foreach(test version load parse_types registry)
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

# The generator alone, on sample schemas, and its determinism.
add_test(
    NAME generator
    COMMAND
        ${Python3_EXECUTABLE} -m unittest discover -v -s
        ${CMAKE_CURRENT_SOURCE_DIR}/generator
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
else()
    message(STATUS "taplo not found: the editor schema is not checked")
endif()
