# crocoddyl-toml

Describe [crocoddyl](https://github.com/loco-3d/crocoddyl) optimal control
problems in TOML files, and build them in C++.

**Status: work in progress.** Files are parsed and validated
(`crocoddyl_toml::load_file`); building crocoddyl models from them is not
implemented yet.

Each type (a residual, an activation, ...) is defined once, by a JSON Schema
file in `schemas/`. At build time, `cmake/crocoddyl_toml_generate.py` turns
the schema files into C++ structs and strict parsers, and writes
`crocoddyl-toml.schema.json`, the JSON Schema of a whole file. Installed in
`share/crocoddyl-toml/`, it lets editors check a file as it is typed: start
the file with `#:schema <path to crocoddyl-toml.schema.json>` (taplo, Even
Better TOML).

## Build

With [nix](https://nixos.org/):

```bash
nix build -L                # Release build, runs the tests
nix develop -c bash -c 'cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug && cmake --build build -j && ctest --test-dir build'
```

Without nix, you need CMake 3.22, a C++17 compiler,
[jrl-cmakemodules](https://github.com/jrl-umi3218/jrl-cmakemodules),
crocoddyl 3.2.0, pinocchio 4.1.0, Eigen 3.4, toml++ 3.4.0 and doctest (for the
tests). The package is plain CMake, so colcon builds it too.

## Acknowledgment

crocoddyl-toml starts from **crocoddyl_yaml** (PAL Robotics, `control/crocoddyl_yaml`,
written by PepMS between 2024-12-16 and 2024-12-20). That library showed that a
crocoddyl OCP can be described in a data file and built by one factory per
model family. crocoddyl-toml keeps that architecture and its idea of reusable
stages, and re-implements the rest: TOML instead of YAML, schema files
compiled into typed C++ code, the crocoddyl 3 and pinocchio 4 APIs, and types
added by other libraries through the same schema files.

## License

BSD-3-Clause, see [LICENSE](LICENSE).
