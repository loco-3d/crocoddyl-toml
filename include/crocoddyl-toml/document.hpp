#pragma once

#include <filesystem>
#include <string_view>

#include "crocoddyl-toml/errors.hpp"
#include "crocoddyl-toml/model.hpp"
#include "crocoddyl-toml/problem.hpp"

namespace crocoddyl_toml {

/// A parsed file: its models, its optional problem, and the application
/// tables (every other top-level table), untouched.
struct Document {
  std::map<std::string, ModelSpec, std::less<>> models;
  std::optional<ProblemSpec> problem;
  toml::table extra;             ///< application tables, untouched
  std::filesystem::path source;  ///< for error messages
};

/// Reads a file. Setup only. Throws ParseError with file:line:col and the
/// key path. Validates every key, including the keys of the types registered
/// so far: register a library's types before loading files that use them.
Document load_file(const std::filesystem::path& path);
/// Same as load_file, from text; `source_name` stands for the file name.
Document load_string(std::string_view toml, std::string_view source_name);

}  // namespace crocoddyl_toml
