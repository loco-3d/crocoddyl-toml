# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/).

## [Unreleased]

* Use crocoddyl's dynamics models where crocoddyl has them (after 3.2.1): `free_fwd` builds a `DynamicsModelConstrainedForward`, `euler` integrates it with the costs and constraints, `full` and `floating_base` build an `ActuationModelMultibody`. A dynamics schema opts in with `"x-dynamics-model": true`; dynamics types returning a differential action model still work there, and their registration warns that it is deprecated. With crocoddyl 3.2.1, nothing changes. `with_cost_residual = false` needs a differential action model, and `control_grav` throws on a dynamics model until loco-3d/crocoddyl#1560 is fixed

## [0.0.5] - 2026-12-20

## [0.0.4] - 2026-12-11

* Update the gepetto/nix flake input in https://github.com/loco-3d/crocoddyl-toml/pull/6
* Export the built-in schema directory from the package prefix for a relative `CMAKE_INSTALL_DATADIR` and as is for an absolute one, so that downstream `crocoddyl_toml_add_types` finds the schemas when a packager moves the CMake configuration (nix `dev` output)
* Declare toml++ through its rosdep key `libtomlplusplus-dev` (ros/rosdistro#55854; none on Ubuntu 22.04)

## [0.0.3] - 2026-12-08

* CMake: print the configuration summaries in https://github.com/loco-3d/crocoddyl-toml/pull/8
* Nix: build with gepetto/nix's crocoddyl-toml recipe (flakoboros `overrideAttrs`) instead of a local `package.nix` in https://github.com/loco-3d/crocoddyl-toml/pull/7

## [0.0.2] - 2026-12-08

* Build crocoddyl models from a parsed document: `build_model` and `build_problem`, with a runnable example and a quickstart in the README, in https://github.com/loco-3d/crocoddyl-toml/pull/2
* Reject `nan` wherever a number is expected; schemas gain `minimum` and `exclusiveMinimum` (count, dt, weights)
* Only the known type families are accepted by CMake, the generator and the registry
* No control limit on the terminal node
* Test dependencies through jrl-cmakemodules v2; `example_robot_descriptions` and `doctest-dev` rosdep keys

## [0.0.1] - 2026-12-02

* First release, in https://github.com/loco-3d/crocoddyl-toml/pull/1: schema files for the file structure and the built-in types, a code generator that writes the parsers at build time, `load_file` and `load_string`, an editor schema checked with taplo, CMake with jrl-cmakemodules v2, a Nix flake and a ROS `package.xml`

[Unreleased]: https://github.com/loco-3d/crocoddyl-toml/compare/v0.0.5...HEAD
[0.0.5]: https://github.com/loco-3d/crocoddyl-toml/compare/v0.0.4...v0.0.5
[0.0.4]: https://github.com/loco-3d/crocoddyl-toml/compare/v0.0.3...v0.0.4
[0.0.3]: https://github.com/loco-3d/crocoddyl-toml/compare/v0.0.2...v0.0.3
[0.0.2]: https://github.com/loco-3d/crocoddyl-toml/compare/v0.0.1...v0.0.2
[0.0.1]: https://github.com/loco-3d/crocoddyl-toml/releases/tag/v0.0.1
