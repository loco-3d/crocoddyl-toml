// Build functions of the built-in actuations.
#include "crocoddyl-toml/actuation/floating_base.hpp"
#include "crocoddyl-toml/actuation/full.hpp"

#if CROCODDYL_TOML_DYNAMICS_MODEL
#include <crocoddyl/multibody/actuations/joint-identity.hpp>
#include <crocoddyl/multibody/actuations/multibody.hpp>
#else
#include <crocoddyl/multibody/actuations/floating-base.hpp>
#include <crocoddyl/multibody/actuations/full.hpp>
#endif

namespace crocoddyl_toml {

std::shared_ptr<crocoddyl::ActuationModelAbstract> build(
    const FullActuationSpec&, const ActuationArgs& args, const Where&) {
#if CROCODDYL_TOML_DYNAMICS_MODEL
  // Every joint, the floating base included, is actuated: identity models.
  const auto& model = *args.context.state->get_pinocchio();
  std::vector<std::shared_ptr<crocoddyl::JointDynamicsModelAbstract>> joints;
  for (pinocchio::JointIndex id = 1;
       id < static_cast<pinocchio::JointIndex>(model.njoints); ++id) {
    joints.push_back(std::make_shared<crocoddyl::JointDynamicsModelIdentity>(
        id, static_cast<std::size_t>(model.joints[id].nq()),
        static_cast<std::size_t>(model.joints[id].nv())));
  }
  return std::make_shared<crocoddyl::ActuationModelMultibody>(
      args.context.state, joints);
#else
  return std::make_shared<crocoddyl::ActuationModelFull>(args.context.state);
#endif
}

/// crocoddyl takes the joint named "root_joint" as the floating base, and
/// without one silently actuates every joint.
std::shared_ptr<crocoddyl::ActuationModelAbstract> build(
    const FloatingBaseActuationSpec&, const ActuationArgs& args,
    const Where& where) {
  if (!args.context.state->get_pinocchio()->existJointName("root_joint")) {
    where.fail(
        "the robot model has no floating base (a joint named \"root_joint\")");
  }
#if CROCODDYL_TOML_DYNAMICS_MODEL
  // Its default: identity models on the joints after the floating base.
  return std::make_shared<crocoddyl::ActuationModelMultibody>(
      args.context.state);
#else
  return std::make_shared<crocoddyl::ActuationModelFloatingBase>(
      args.context.state);
#endif
}

}  // namespace crocoddyl_toml
