cmake_minimum_required(VERSION 3.22)

project(
    crocoddyl-toml
    VERSION 0.0.3
    DESCRIPTION "Optimal control problem descriptions in TOML for crocoddyl"
    HOMEPAGE_URL "https://github.com/loco-3d/crocoddyl-toml"
    LANGUAGES CXX
)

find_package(jrl-cmakemodules REQUIRED CONFIG)
jrl_configure_defaults()

jrl_option(BUILD_SHARED_LIBS "Build using shared libraries" ON)
jrl_option(BUILD_TESTING "Build unit tests" OFF)

# Dependencies.
jrl_find_package(OpenMP COMPONENTS CXX)
jrl_find_package(Eigen3 CONFIG REQUIRED EXPECTED_TARGETS Eigen3::Eigen)
jrl_find_package(
    pinocchio
    CONFIG
    REQUIRED
    EXPECTED_TARGETS pinocchio::pinocchio
)
jrl_find_package(
    crocoddyl
    CONFIG
    REQUIRED
    EXPECTED_TARGETS crocoddyl::crocoddyl
)
jrl_find_package(
    tomlplusplus
    CONFIG
    REQUIRED
    EXPECTED_TARGETS tomlplusplus::tomlplusplus
)

# The code generator needs Python 3 at build time, standard library only.
jrl_find_package(Python3 REQUIRED COMPONENTS Interpreter)
include(cmake/crocoddyl_toml_add_types.cmake)

# Main library.
add_library(${PROJECT_NAME})
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
# The build functions of the built-in types: one file per family, so that
# each translation unit includes only its part of crocoddyl.
target_sources(
    ${PROJECT_NAME}
    PRIVATE
        src/build.cpp
        src/build/activation.cpp
        src/build/actuation.cpp
        src/build/constraint.cpp
        src/build/dynamics.cpp
        src/build/integrator.cpp
        src/build/residual.cpp
        src/document.cpp
        src/parse.cpp
)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)
set_target_properties(${PROJECT_NAME} PROPERTIES VERSION ${PROJECT_VERSION})
target_include_directories(
    ${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
# crocoddyl's ActuationModelFloatingBase has members only without NDEBUG
# (crocoddyl/multibody/actuations/floating-base.hpp), and an extern template:
# a debug build that creates one from a release crocoddyl gets the library's
# constructor, our destructor, and crashes. Create it as the library sees it.
set_source_files_properties(
    src/build/actuation.cpp
    PROPERTIES COMPILE_DEFINITIONS NDEBUG
)
target_link_libraries(
    ${PROJECT_NAME}
    PUBLIC
        Eigen3::Eigen
        pinocchio::pinocchio
        crocoddyl::crocoddyl
        tomlplusplus::tomlplusplus
)
# A compiled toml++ (a shared library, as in nix or Debian) brings its own
# implementation. A header-only one is compiled once, in src/toml_impl.cpp,
# so that no other translation unit pays for it; users of the library must
# then see the same setting.
get_target_property(TOMLPLUSPLUS_TYPE tomlplusplus::tomlplusplus TYPE)
if(TOMLPLUSPLUS_TYPE STREQUAL "INTERFACE_LIBRARY")
    target_sources(${PROJECT_NAME} PRIVATE src/toml_impl.cpp)
    target_compile_definitions(${PROJECT_NAME} PUBLIC TOML_HEADER_ONLY=0)
endif()
jrl_target_generate_config_header(${PROJECT_NAME} PUBLIC)
jrl_target_headers(
    ${PROJECT_NAME}
    PUBLIC
    HEADERS
        include/${PROJECT_NAME}/build.hpp
        include/${PROJECT_NAME}/detail/parse.hpp
        include/${PROJECT_NAME}/document.hpp
        include/${PROJECT_NAME}/errors.hpp
        include/${PROJECT_NAME}/spec.hpp
    BASE_DIRS include
)

# The file structure, then the built-in types: one schema file each, from
# which the build generates the structs, parsers and editor schema.
crocoddyl_toml_add_types(${PROJECT_NAME} SCHEMAS
    schemas/constraint.schema.json
    schemas/cost.schema.json
    schemas/model.schema.json
    schemas/problem.schema.json
    schemas/problem_node.schema.json
)
crocoddyl_toml_add_types(${PROJECT_NAME} FAMILY dynamics SCHEMAS
    schemas/dynamics/free_fwd.schema.json
)
crocoddyl_toml_add_types(${PROJECT_NAME} FAMILY integrator SCHEMAS
    schemas/integrator/euler.schema.json
)
crocoddyl_toml_add_types(${PROJECT_NAME} FAMILY actuation SCHEMAS
    schemas/actuation/floating_base.schema.json
    schemas/actuation/full.schema.json
)
crocoddyl_toml_add_types(${PROJECT_NAME} FAMILY residual SCHEMAS
    schemas/residual/control.schema.json
    schemas/residual/control_grav.schema.json
    schemas/residual/frame_placement.schema.json
    schemas/residual/frame_rotation.schema.json
    schemas/residual/frame_translation.schema.json
    schemas/residual/frame_velocity.schema.json
    schemas/residual/state.schema.json
)
crocoddyl_toml_add_types(${PROJECT_NAME} FAMILY activation SCHEMAS
    schemas/activation/quad.schema.json
    schemas/activation/weighted_quad.schema.json
)
crocoddyl_toml_add_types(${PROJECT_NAME} FAMILY constraint SCHEMAS
    schemas/constraint/control_limit.schema.json
    schemas/constraint/residual.schema.json
)
get_target_property(
    CROCODDYL_TOML_GENERATED_DIR
    ${PROJECT_NAME}
    CROCODDYL_TOML_GENERATED_DIR
)
get_target_property(
    CROCODDYL_TOML_EDITOR_SCHEMA
    ${PROJECT_NAME}
    CROCODDYL_TOML_EDITOR_SCHEMA
)

# The built-in schemas, for the editor schema of the test library adding a type.
set(CROCODDYL_TOML_SCHEMA_DIR ${PROJECT_SOURCE_DIR}/schemas)

# Unit tests.
if(BUILD_TESTING)
    jrl_find_package(
        doctest
        CONFIG
        REQUIRED
        EXPECTED_TARGETS doctest::doctest
    )
    jrl_find_package(
        example-robot-data
        CONFIG
        REQUIRED
        EXPECTED_TARGETS example-robot-data::example-robot-data
    )
    jrl_include_ctest()
    add_subdirectory(tests)
    add_subdirectory(examples)
endif()

# Installation. Downstream projects find crocoddyl_toml_add_types and the
# built-in schemas (for their editor schema) through the package
# configuration. A relative data directory is exported from the package
# prefix (relocatable); an absolute one as is, which still holds when a
# packager moves the configuration elsewhere (nix's dev output).
set(CROCODDYL_TOML_CMAKE_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})
set(CROCODDYL_TOML_SCHEMA_INSTALL_DIR
    ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}/schemas
)
if(NOT IS_ABSOLUTE "${CROCODDYL_TOML_SCHEMA_INSTALL_DIR}")
    set(CROCODDYL_TOML_SCHEMA_INSTALL_DIR
        "\${PACKAGE_PREFIX_DIR}/${CROCODDYL_TOML_SCHEMA_INSTALL_DIR}"
    )
endif()
install(
    DIRECTORY ${CROCODDYL_TOML_GENERATED_DIR}/include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install(
    FILES ${CROCODDYL_TOML_EDITOR_SCHEMA}
    DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}
)
install(
    DIRECTORY schemas/
    DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}/schemas
)
install(
    FILES cmake/crocoddyl_toml_add_types.cmake cmake/crocoddyl_toml_generate.py
    DESTINATION ${CROCODDYL_TOML_CMAKE_DIR}
)
jrl_add_export_component(NAME ${PROJECT_NAME} TARGETS ${PROJECT_NAME})
jrl_export_package(
    CMAKE_FILES_INSTALL_DIR ${CROCODDYL_TOML_CMAKE_DIR}
    PACKAGE_CONFIG_EXTRA_CONTENT
        "set(CROCODDYL_TOML_SCHEMA_DIR \"${CROCODDYL_TOML_SCHEMA_INSTALL_DIR}\")
include(\"\${CMAKE_CURRENT_LIST_DIR}/crocoddyl_toml_add_types.cmake\")"
)

jrl_print_dependencies_summary()
jrl_print_options_summary()
