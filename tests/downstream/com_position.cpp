// Build function of the downstream residual. Its struct, parser and
// registration are generated from residual/com_position.schema.json in
// namespace downstream (crocoddyl_toml_add_types in tests/CMakeLists.txt).
#include "downstream/residual/com_position.hpp"

#include <crocoddyl/multibody/residuals/com-position.hpp>

namespace downstream {

std::shared_ptr<crocoddyl::ResidualModelAbstract> build(
    const ComPositionResidualSpec& spec,
    const crocoddyl_toml::ResidualArgs& args, const crocoddyl_toml::Where&) {
  return std::make_shared<crocoddyl::ResidualModelCoMPosition>(
      args.context.state, spec.cref, args.nu);
}

}  // namespace downstream
