cmake_minimum_required(VERSION 3.22)

# Project properties
set(PROJECT_NAMESPACE loco-3d)
set(PROJECT_NAME crocoddyl-toml)
set(PROJECT_DESCRIPTION
    "Optimal control problem descriptions in TOML for crocoddyl"
)
set(PROJECT_URL https://github.com/${PROJECT_NAMESPACE}/${PROJECT_NAME})

# Project options
option(BUILD_PYTHON_INTERFACE "Build the python binding" OFF)
option(BUILD_SHARED_LIBS "Build using shared libraries" ON)

# Project configuration
set(PROJECT_USE_CMAKE_EXPORT TRUE)
set(CUSTOM_HEADER_DIR ${PROJECT_NAME})

# JRL-cmakemodule setup
find_package(jrl-cmakemodules REQUIRED CONFIG)
get_property(
    JRL_CMAKE_MODULES
    TARGET jrl-cmakemodules::jrl-cmakemodules
    PROPERTY INTERFACE_INCLUDE_DIRECTORIES
)
include("${JRL_CMAKE_MODULES}/base.cmake")

# Project definition
compute_project_args(PROJECT_ARGS LANGUAGES CXX)
project(${PROJECT_NAME} ${PROJECT_ARGS})
check_minimal_cxx_standard(17 ENFORCE)

# Project dependencies. The minimums are the oldest versions found on NixOS and
# on Ubuntu 22.04, 24.04 and 26.04.
# crocoddyl's installed config links OpenMP without looking it up.
find_package(OpenMP COMPONENTS CXX)
add_project_dependency(Eigen3 3.4 REQUIRED)
add_project_dependency(pinocchio 4.1.0 REQUIRED)
add_project_dependency(crocoddyl 3.2.0 REQUIRED)
add_project_dependency(tomlplusplus 3.4.0 REQUIRED)

# The code generator (T5.2) needs Python 3 at build time, standard library only.
# find_package(Python3 REQUIRED COMPONENTS Interpreter) is added with it.

# Main Library
set(${PROJECT_NAME}_HEADERS include/${PROJECT_NAME}/version.hpp)

set(${PROJECT_NAME}_SOURCES src/toml_impl.cpp src/version.cpp)

add_library(
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_SOURCES}
    ${${PROJECT_NAME}_HEADERS}
)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
target_include_directories(
    ${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
# toml++ is compiled once, in src/toml_impl.cpp, so that no other translation
# unit pays for it. Users of the library must see the same setting.
target_compile_definitions(${PROJECT_NAME} PUBLIC TOML_HEADER_ONLY=0)
target_link_libraries(
    ${PROJECT_NAME}
    PUBLIC
        Eigen3::Eigen
        pinocchio::pinocchio
        crocoddyl::crocoddyl
        tomlplusplus::tomlplusplus
)

# Python bindings: reserved, there are none yet.
if(BUILD_PYTHON_INTERFACE)
    message(FATAL_ERROR "BUILD_PYTHON_INTERFACE: no Python bindings yet")
endif()

# Unit tests
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Installation
install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${TARGETS_EXPORT_NAME}
    DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
