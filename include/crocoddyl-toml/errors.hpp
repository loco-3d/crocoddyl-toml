#pragma once

#include <stdexcept>

namespace crocoddyl_toml {

/// An error in a file. The message starts with file:line:col and the key
/// path: "goal.toml:14:1: models.running.costs.goal.residual.frame: ...".
class ParseError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

}  // namespace crocoddyl_toml
