find_package(doctest REQUIRED)

foreach(test version load parse_types registry)
    add_unit_test(${test} ${test}.cpp)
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
