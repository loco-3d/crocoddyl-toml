// Build function of the downstream dynamics, which returns a differential
// action model: where crocoddyl has dynamics models, registering it warns
// that it is deprecated, and it still builds.
#include "downstream/dynamics/differential_free_fwd.hpp"

#include <crocoddyl/multibody/actions/free-fwddyn.hpp>

namespace downstream {

std::shared_ptr<crocoddyl::DifferentialActionModelAbstract> build(
    const DifferentialFreeFwdDynamicsSpec&,
    const crocoddyl_toml::DynamicsArgs& args, const crocoddyl_toml::Where&) {
  return std::make_shared<crocoddyl::DifferentialActionModelFreeFwdDynamics>(
      args.context.state, args.actuation, args.costs, args.constraints);
}

}  // namespace downstream
