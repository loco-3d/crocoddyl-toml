# crocoddyl-toml

Write a [crocoddyl](https://github.com/loco-3d/crocoddyl) optimal control
problem in a TOML file instead of C++ code. Change a weight, a goal or the
horizon, run again: no recompilation.

```toml
format = 1

[models.running]
dynamics = {type = "free_fwd"}
integrator = {type = "euler"}
actuation = {type = "full"}

[models.running.costs.goal]
weight = 10.0
residual = {type = "frame_translation", frame = "panda_hand", translation = [0.4, 0.2, 0.6]}
```

```cpp
auto document = crocoddyl_toml::load_file("goal_reaching.toml");
auto problem = crocoddyl_toml::build_problem(document, {state, nullptr, nullptr}, x0);
crocoddyl::SolverFDDP solver(problem);  // a plain crocoddyl problem
```

**Status:** young (version 0.0.x), C++ only, no Python bindings yet. The
[types](#built-in-types) cover goal reaching on fixed-base and floating-base
robots; other projects add theirs ([Add your own type](#add-your-own-type)).

## Try it in five minutes

The example [examples/goal_reaching.toml](examples/goal_reaching.toml) moves
the hand of the Panda arm (from example-robot-data) to a point.
[examples/goal_reaching.cpp](examples/goal_reaching.cpp) loads it, solves it
and prints where the hand ends up.

### With nix

[Install nix](https://nixos.org/download/) with flakes enabled, then:

```bash
git clone https://github.com/loco-3d/crocoddyl-toml
cd crocoddyl-toml
nix develop   # a shell with every dependency; the first time downloads them
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build -j4
./build/bin/goal_reaching examples/goal_reaching.toml
```

### With ROS 2 (Humble, Jazzy or newer, on Ubuntu)

```bash
mkdir -p ~/ws/src && cd ~/ws/src
git clone https://github.com/loco-3d/crocoddyl-toml
cd ~/ws
source /opt/ros/$ROS_DISTRO/setup.bash
rosdep install --from-paths src --ignore-src -y
sudo apt install doctest-dev libtomlplusplus-dev   # no rosdep keys for these
colcon build --packages-select crocoddyl-toml --cmake-args -DBUILD_TESTING=ON
./build/crocoddyl-toml/bin/goal_reaching src/crocoddyl-toml/examples/goal_reaching.toml
```

Ubuntu 22.04 (Humble) has no `libtomlplusplus-dev`: install toml++ 3.4.0
from [its sources](https://github.com/marzer/tomlplusplus) (`cmake -S . -B
build && sudo cmake --install build`).

### What you should see

```text
nodes: 100, iterations: 16, cost: 0.676489
panda_hand at the end: 0.401222 0.200431  0.60117
```

Now open `examples/goal_reaching.toml`, change `translation`, a `weight` or
the `count` of nodes, and run the last command again.

Mistakes are reported with the file, line, column and key:

```text
goal_reaching.toml:21:1: models.running.costs.goal.wieght: unknown key (known keys: activation, active, residual, weight)
goal_reaching.toml:26:20: models.running.costs.posture.residual.type: unknown residual type "stat" (known: control, control_grav, frame_placement, frame_rotation, frame_translation, frame_velocity, state)
goal_reaching.toml:22:12: models.running.costs.goal.residual.frame: no frame "panda_hnad" in the robot model "panda"
```

## Use it in your project

CMake:

```cmake
find_package(crocoddyl-toml REQUIRED)
target_link_libraries(my_app PRIVATE crocoddyl-toml::crocoddyl-toml)
```

C++ (the whole program is [examples/goal_reaching.cpp](examples/goal_reaching.cpp)):

```cpp
#include <crocoddyl-toml/build.hpp>
#include <crocoddyl-toml/document.hpp>

// Read and check the whole file. Throws crocoddyl_toml::ParseError.
const crocoddyl_toml::Document document = crocoddyl_toml::load_file("goal_reaching.toml");

// What the file cannot know: your robot. `state` is a crocoddyl::StateMultibody.
// The two nullptr: the actuation comes from the file, and no geometry model.
const crocoddyl_toml::BuildContext context{state, nullptr, nullptr};

// The whole horizon of the [problem] table, starting at x0...
std::shared_ptr<crocoddyl::ShootingProblem> problem =
    crocoddyl_toml::build_problem(document, context, x0);

// ...or one node at a time, to assemble the problem yourself.
// Each call returns new objects: nodes never share a model.
auto running = crocoddyl_toml::build_model(document, "running", context, 0.01);
auto terminal = crocoddyl_toml::build_model(document, "terminal", context, 0.0);
```

Building throws `crocoddyl_toml::BuildError` when the file does not fit the
robot: an unknown frame, or a vector of the wrong size (`xref` must have nx
values, `uref` nu, ...). Its message has the same file:line:col and key path.

## The file format

A file has three parts: `format` (required), the models, and the
`[problem]` (only `build_problem` needs it). Numbers can be written `1` or
`1.0`.

```toml
format = 1                          # always 1 for now

[models.<name>]                     # one per kind of node; you choose the names
dynamics = {type = "free_fwd"}
integrator = {type = "euler"}
actuation = {type = "full"}         # leave it out if your code gives one (BuildContext)

[models.<name>.costs.<cost name>]   # any number of costs
weight = 1.0                        # default 1.0
active = true                       # default true
residual = {type = "state"}         # what should be zero
activation = {type = "quad"}        # how it is penalised; default quad

[models.<name>.constraints.<constraint name>]   # any number of constraints
type = "residual"                   # default "residual"
residual = {type = "state"}
lower = -1.0                        # a number is used for every component
upper = 1.0

[problem]                           # the horizon: running nodes in order, then one terminal node
nodes = [
  {model = "<name>", count = 20, dt = 0.01},
  {model = "<name>", count = 10, dt = 0.02},
]
terminal = "<name>"
```

`{type = "state", xref = [...]}` and a sub-table are the same thing in TOML:

```toml
[models.running.costs.goal.residual]
type = "frame_placement"
frame = "panda_hand"
pose = {translation = [0.4, 0.2, 0.6], quaternion = [0, 0, 0, 1]}
```

Any other top-level table (say `[my_controller]`) is left alone and given to
you in `Document::extra`, so one file can also hold your application's
settings.

Constraints are built into the crocoddyl model, but `SolverFDDP` ignores
them: use a solver that handles them, such as
[mim_solvers](https://github.com/machines-in-motion/mim_solvers)' CSQP.

### Built-in types

Keys in **bold** are required. Sizes: nx and nv come from the robot, nu from
the actuation, nr is the size of the residual.

| Family | `type` | crocoddyl class | Keys (default) |
|---|---|---|---|
| dynamics | `free_fwd` | `DynamicsModelConstrainedForward`, no implicit constraint (`DifferentialActionModelFreeFwdDynamics`*) | none |
| integrator | `euler` | `IntegratedActionModelEuler` | `with_cost_residual` (true; false only with a differential action model) |
| actuation | `full` | `ActuationModelMultibody`, identity on every joint (`ActuationModelFull`*) | none |
| actuation | `floating_base` | `ActuationModelMultibody` (`ActuationModelFloatingBase`*) | none |

\* With crocoddyl 3.2.1 and older, which have no dynamics models
(`crocoddyl/core/dynamics-base.hpp`).
| residual | `state` | `ResidualModelState` | `xref`, nx values (zero configuration, at rest) |
| residual | `control` | `ResidualModelControl` | `uref`, nu values (zero) |
| residual | `control_grav` | `ResidualModelControlGrav` | none |
| residual | `frame_placement` | `ResidualModelFramePlacement` | **`frame`**, `pose` = {`translation` [x, y, z], `quaternion` [x, y, z, w]} (identity) |
| residual | `frame_translation` | `ResidualModelFrameTranslation` | **`frame`**, `translation` [x, y, z] (zero) |
| residual | `frame_rotation` | `ResidualModelFrameRotation` | **`frame`**, `quaternion` [x, y, z, w] (identity) |
| residual | `frame_velocity` | `ResidualModelFrameVelocity` | **`frame`**, `twist` 6 values (zero), `reference_frame`: `"world"` (default), `"local"` or `"local_world_aligned"` |
| activation | `quad` | `ActivationModelQuad` | none |
| activation | `weighted_quad` | `ActivationModelWeightedQuad` | **`weights`**, nr values or one number |
| constraint | `residual` | `ConstraintModelResidual` | **`residual`**, `lower` (-inf), `upper` (inf), nr values or one number; `terminal` (true: also on the terminal node) |
| constraint | `control_limit` | `ConstraintModelResidual` on the control | none: the bounds are the robot model's `effortLimit` |

Positions are in meters, in the world frame. Quaternions are written w last.
The complete reference of each type, with descriptions, is its file in
[schemas/](schemas/).

### Check a file in your editor

The build writes `crocoddyl-toml.schema.json`, a JSON Schema of the whole
format (installed in `share/crocoddyl-toml/`; in a build directory, under
`crocoddyl_toml/crocoddyl-toml/`). Put its path on the first line of your
file:

```toml
#:schema /path/to/share/crocoddyl-toml/crocoddyl-toml.schema.json
```

VS Code with the *Even Better TOML* extension, or any editor using
[taplo](https://taplo.tamasfe.dev/), then completes the keys, shows their
documentation and underlines mistakes as you type. On the command line:
`taplo check --schema file:///path/to/crocoddyl-toml.schema.json my_file.toml`.

## Add your own type

A library adds a type (a residual from another package, for instance) with
two files and two lines, and no change to crocoddyl-toml. A complete, tested
example is [tests/downstream/](tests/downstream/), which adds the residual
`com_position`.

1. **A schema file** `residual/com_position.schema.json`, named after the type
   and placed in a directory named after its family (`dynamics`,
   `integrator`, `actuation`, `residual`, `activation` or `constraint`). It
   lists the keys, their types and defaults
   ([example](tests/downstream/residual/com_position.schema.json)).
2. **CMake** generates, from it, a struct (`ComPositionResidualSpec`), its
   parser, a registration function and an editor schema that knows the new
   type:

   ```cmake
   find_package(crocoddyl-toml REQUIRED)
   add_library(my_lib com_position.cpp)
   crocoddyl_toml_add_types(my_lib FAMILY residual SCHEMAS residual/com_position.schema.json)
   ```

3. **A build function** that turns the struct into the crocoddyl model, in a
   namespace named after the target (`-` becomes `_`)
   ([example](tests/downstream/com_position.cpp)):

   ```cpp
   #include "my_lib/residual/com_position.hpp"  // generated

   namespace my_lib {
   std::shared_ptr<crocoddyl::ResidualModelAbstract> build(
       const ComPositionResidualSpec& spec,
       const crocoddyl_toml::ResidualArgs& args, const crocoddyl_toml::Where&) {
     return std::make_shared<crocoddyl::ResidualModelCoMPosition>(
         args.context.state, spec.cref, args.nu);
   }
   }  // namespace my_lib
   ```

4. **Register** the types once, before loading files that use them:

   ```cpp
   #include "my_lib/types.hpp"  // generated
   my_lib::register_my_lib_types();
   ```

Each family's build function has its own arguments
([include/crocoddyl-toml/build.hpp](include/crocoddyl-toml/build.hpp)):

| Family | Returns (crocoddyl) | Arguments |
|---|---|---|
| dynamics | `DynamicsModelAbstract`, or `DifferentialActionModelAbstract` (see below) | `DynamicsArgs`: context, actuation, costs, constraints (or nullptr) |
| integrator | `ActionModelAbstract` | `IntegratorArgs`: dynamics, dt; with crocoddyl's dynamics models, dynamics_model, costs, constraints |
| actuation | `ActuationModelAbstract` | `ActuationArgs`: context |
| residual | `ResidualModelAbstract` | `ResidualArgs`: context, nu |
| activation | `ActivationModelAbstract` | `ActivationArgs`: nr, residual (its type, for messages) |
| constraint | `ConstraintModelAbstract` | `ConstraintArgs`: context, nu |

crocoddyl's dynamics models (after 3.2.1; `CROCODDYL_TOML_DYNAMICS_MODEL` is
1) leave the costs and constraints to the integrator. A dynamics type whose
schema has `"x-dynamics-model": true` then returns a `DynamicsModelAbstract`
and gets no costs nor constraints; its integrator gets them, with
`dynamics_model`. Without crocoddyl's dynamics models, it returns a
`DifferentialActionModelAbstract`, as the other dynamics types: the build
function is written for both (`#if CROCODDYL_TOML_DYNAMICS_MODEL`). A dynamics
type returning a `DifferentialActionModelAbstract` holds the costs and
constraints, and its integrator gets it as `dynamics`; with crocoddyl's
dynamics models it still works, and its registration warns that it is
deprecated, as crocoddyl deprecates integrating one.

`Where` reports errors at the right place in the file: `where.fail(key,
message)`, `where.sized(key, value, size, "nv of the robot")` to check a
vector's size, and `frame_id(*args.context.state, name, where)` to find a
frame. A
registered name must be new: registering one twice throws.

## Develop

```bash
nix build -L   # Release build and every test
nix develop -c bash -c 'cmake -S . -B build -DBUILD_TESTING=ON -DCMAKE_BUILD_TYPE=Debug && cmake --build build -j4 && ctest --test-dir build'
```

Without nix you need CMake 3.22, a C++17 compiler,
[jrl-cmakemodules](https://github.com/jrl-umi3218/jrl-cmakemodules),
crocoddyl 3, pinocchio, Eigen 3.4, toml++ 3, Python 3 (build time only), and
doctest, example-robot-data and optionally taplo for the tests and examples.

How it works: each type is a JSON Schema file in `schemas/`. At build time,
`cmake/crocoddyl_toml_generate.py` turns each one into a C++ struct and a
strict parser, and writes `crocoddyl-toml.schema.json` for editors. The build
functions, in `src/build/`, are written by hand.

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
