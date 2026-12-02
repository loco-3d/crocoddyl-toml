# The example of the README, also run as a test so that it keeps working.
find_package(example-robot-data REQUIRED)
add_executable(goal_reaching goal_reaching.cpp)
target_link_libraries(
    goal_reaching
    PRIVATE
        ${PROJECT_NAME}::${PROJECT_NAME}
        example-robot-data::example-robot-data
)
add_test(
    NAME example_goal_reaching
    COMMAND goal_reaching ${CMAKE_CURRENT_SOURCE_DIR}/goal_reaching.toml
)
set_tests_properties(
    example_goal_reaching
    PROPERTIES PASS_REGULAR_EXPRESSION "panda_hand at the end"
)
