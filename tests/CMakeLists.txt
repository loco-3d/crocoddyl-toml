find_package(doctest REQUIRED)

add_unit_test(version version.cpp)
target_link_libraries(
    version
    PRIVATE ${PROJECT_NAME}::${PROJECT_NAME} doctest::doctest
)
