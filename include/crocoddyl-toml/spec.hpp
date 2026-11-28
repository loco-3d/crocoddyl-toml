#pragma once

// What the generated structs (crocoddyl-toml/<family>/<type>.hpp) are made
// of, so that each generated header needs only this include.

#include <Eigen/Core>
#include <Eigen/Geometry>
#include <any>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <pinocchio/spatial.hpp>
#include <string>
#include <string_view>
#include <toml++/toml.hpp>
#include <variant>
#include <vector>

namespace crocoddyl_toml {

/// Path of a key from the root of the file, as written in error messages:
/// "models.running.costs.goal.residual", "problem.nodes[1].dt".
class KeyPath {
 public:
  KeyPath() = default;

  /// The path of `key` in the table at this path. Keys that are not bare
  /// TOML keys are quoted.
  KeyPath operator/(std::string_view key) const;
  /// The path of item `index` of the array at this path.
  KeyPath operator[](std::size_t index) const;

  const std::string& str() const { return path_; }

 private:
  explicit KeyPath(std::string path) : path_(std::move(path)) {}

  std::string path_;
};

/// A value of a family (a residual, an activation, ...): its `type` and the
/// generated struct of that type (StateResidualSpec, ...).
struct TypedSpec {
  std::string type;
  std::any spec;
  /// Where the table was read, so that errors found when building (sizes,
  /// frames) can name it too. The file is Document::source.
  KeyPath path;
  toml::source_position position;

  /// The struct of the type. Throws std::bad_any_cast if it is not a T.
  template <class T>
  const T& as() const {
    return std::any_cast<const T&>(spec);
  }
};

}  // namespace crocoddyl_toml
