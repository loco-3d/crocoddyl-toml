// Loads an OCP file, builds its [problem] for example-robot-data's panda,
// solves it with crocoddyl's FDDP and prints where the hand ends up.
//
// Usage: goal_reaching <file.toml>
#include <crocoddyl/core/solvers/fddp.hpp>
#include <crocoddyl/multibody/states/multibody.hpp>
#include <exception>
#include <iostream>
#include <pinocchio/algorithm/frames.hpp>
#include <pinocchio/parsers/urdf.hpp>

#include "crocoddyl-toml/build.hpp"
#include "crocoddyl-toml/document.hpp"

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "usage: " << argv[0] << " <file.toml>\n";
    return 2;
  }
  try {
    // The robot: a pinocchio model, and crocoddyl's state on it.
    auto robot = std::make_shared<pinocchio::Model>();
    pinocchio::urdf::buildModel(EXAMPLE_ROBOT_DATA_MODEL_DIR
                                "/panda_description/urdf/panda.urdf",
                                *robot);
    auto state = std::make_shared<crocoddyl::StateMultibody>(robot);

    // The file: read and checked, then built into a crocoddyl problem that
    // starts at the zero configuration, at rest.
    const crocoddyl_toml::Document document =
        crocoddyl_toml::load_file(argv[1]);
    const crocoddyl_toml::BuildContext context{state, nullptr, nullptr};
    auto problem =
        crocoddyl_toml::build_problem(document, context, state->zero());

    crocoddyl::SolverFDDP solver(problem);
    solver.solve(crocoddyl::DEFAULT_VECTOR, crocoddyl::DEFAULT_VECTOR, 100);

    pinocchio::Data data(*robot);
    pinocchio::framesForwardKinematics(*robot, data,
                                       solver.get_xs().back().head(robot->nq));
    std::cout
        << "nodes: " << problem->get_T()
        << ", iterations: " << solver.get_iter()
        << ", cost: " << solver.get_cost() << "\n"
        << "panda_hand at the end: "
        << data.oMf[robot->getFrameId("panda_hand")].translation().transpose()
        << "\n";
  } catch (const std::exception& error) {
    // ParseError and BuildError say where: file:line:col and the key path.
    std::cerr << error.what() << "\n";
    return 1;
  }
}
