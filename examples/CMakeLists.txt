# The example of the README, also run as a test so that it keeps working.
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
# With crocoddyl's dynamics models, its control_grav cost does not take their
# data yet (https://github.com/loco-3d/crocoddyl/issues/1560): until then, the
# example stops there.
get_target_property(
    crocoddyl_includes
    crocoddyl::crocoddyl
    INTERFACE_INCLUDE_DIRECTORIES
)
find_file(
    CROCODDYL_TOML_DYNAMICS_BASE
    crocoddyl/core/dynamics-base.hpp
    PATHS ${crocoddyl_includes}
    NO_DEFAULT_PATH
)
if(CROCODDYL_TOML_DYNAMICS_BASE)
    set(expected "DataCollectorActMultibodyTpl")
else()
    set(expected "panda_hand at the end")
endif()
set_tests_properties(
    example_goal_reaching
    PROPERTIES PASS_REGULAR_EXPRESSION "${expected}"
)
