#pragma once

#include <string_view>

namespace crocoddyl_toml {

/// Version of the library, "major.minor.patch".
std::string_view version() noexcept;

}  // namespace crocoddyl_toml
