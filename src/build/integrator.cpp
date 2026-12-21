// Build functions of the built-in integrators.
#include <crocoddyl/core/integrator/euler.hpp>

#include "crocoddyl-toml/integrator/euler.hpp"

namespace crocoddyl_toml {

std::shared_ptr<crocoddyl::ActionModelAbstract> build(
    const EulerIntegratorSpec& spec, const IntegratorArgs& args,
    const Where& where) {
#if CROCODDYL_TOML_DYNAMICS_MODEL
  if (args.dynamics_model != nullptr) {
    if (!spec.with_cost_residual) {
      where.fail("with_cost_residual",
                 "false needs a dynamics type returning a differential action "
                 "model: crocoddyl's integrators of dynamics models always "
                 "compute the cost residuals");
    }
    return std::make_shared<crocoddyl::IntegratedActionModelEuler>(
        args.dynamics_model, args.costs, args.constraints, nullptr,
        std::make_shared<crocoddyl::IntegratorTime>(args.dt));
  }
#else
  (void)where;
#endif
  return std::make_shared<crocoddyl::IntegratedActionModelEuler>(
      args.dynamics, args.dt, spec.with_cost_residual);
}

}  // namespace crocoddyl_toml
