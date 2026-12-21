// Build functions of the built-in dynamics.
#include "crocoddyl-toml/dynamics/free_fwd.hpp"

#if CROCODDYL_TOML_DYNAMICS_MODEL
#include <crocoddyl/multibody/dynamics/constrained-forward.hpp>
#include <crocoddyl/multibody/implicit-constraints/multiple-implicit-constraints.hpp>
#else
#include <crocoddyl/core/constraints/constraint-manager.hpp>
#include <crocoddyl/core/costs/cost-sum.hpp>
#include <crocoddyl/multibody/actions/free-fwddyn.hpp>
#endif

namespace crocoddyl_toml {

#if CROCODDYL_TOML_DYNAMICS_MODEL
std::shared_ptr<crocoddyl::DynamicsModelAbstract> build(
    const FreeFwdDynamicsSpec&, const DynamicsArgs& args, const Where&) {
  const auto& state = args.context.state;
  return std::make_shared<crocoddyl::DynamicsModelConstrainedForward>(
      state, args.actuation,
      std::make_shared<crocoddyl::ImplicitConstraintModelMultiple>(
          state, args.actuation->get_nu()));
}
#else
std::shared_ptr<crocoddyl::DifferentialActionModelAbstract> build(
    const FreeFwdDynamicsSpec&, const DynamicsArgs& args, const Where&) {
  return std::make_shared<crocoddyl::DifferentialActionModelFreeFwdDynamics>(
      args.context.state, args.actuation, args.costs, args.constraints);
}
#endif

}  // namespace crocoddyl_toml
