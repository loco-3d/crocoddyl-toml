#include "crocoddyl-toml/document.hpp"

#include <fstream>
#include <sstream>

#include "crocoddyl-toml/detail/parse.hpp"
#include "crocoddyl-toml/types.hpp"

namespace crocoddyl_toml {

namespace {

constexpr int kFormat = 1;

/// The problem's model names must name models of the file.
void check_problem_models(const Document& document, const toml::table& root) {
  const KeyPath nodes = KeyPath() / "problem" / "nodes";
  const auto check = [&](const std::string& name, const KeyPath& path) {
    if (document.models.find(name) != document.models.end()) return;
    std::string models;
    for (const auto& model : document.models) {
      models += (models.empty() ? "" : ", ") + model.first;
    }
    const toml::node* node = root.at_path(path.str()).node();
    detail::fail(node->source(), path,
                 "unknown model \"" + name +
                     "\" (models: " + (models.empty() ? "none" : models) + ")");
  };
  for (std::size_t i = 0; i < document.problem->nodes.size(); ++i) {
    check(document.problem->nodes[i].model, nodes[i] / "model");
  }
  check(document.problem->terminal, KeyPath() / "problem" / "terminal");
}

}  // namespace

Document load_string(std::string_view toml, std::string_view source_name) {
  register_crocoddyl_toml_types();
  toml::table root;
  try {
    root = toml::parse(toml, source_name);
  } catch (const toml::parse_error& error) {
    detail::fail(error.source(), KeyPath(), error.description());
  }

  Document document;
  document.source = source_name;
  const KeyPath format = KeyPath() / "format";
  const int version =
      detail::read_integer(detail::require(root, "format", KeyPath()), format);
  if (version != kFormat) {
    detail::fail(root.get("format")->source(), format,
                 "unsupported format " + std::to_string(version) +
                     ", this version of crocoddyl-toml reads format = " +
                     std::to_string(kFormat));
  }
  if (const toml::node* node = root.get("models")) {
    document.models = detail::read_map<ModelSpec>(*node, KeyPath() / "models");
  }
  if (const toml::node* node = root.get("problem")) {
    const KeyPath path = KeyPath() / "problem";
    document.problem =
        ProblemSpec::parse(detail::read_table(*node, path), path);
    check_problem_models(document, root);
  }
  for (auto&& [key, node] : root) {
    if (key == "format" || key == "models" || key == "problem") continue;
    if (!node.is_table()) {
      detail::fail(key.source(), KeyPath() / key.str(),
                   "unknown key (top-level keys other than format, models "
                   "and problem are application tables)");
    }
    // Moved, not copied: a copy would lose the source positions that the
    // application needs for its own error messages.
    document.extra.insert(key, std::move(*node.as_table()));
  }
  return document;
}

Document load_file(const std::filesystem::path& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) throw ParseError(path.string() + ": cannot open the file");
  std::ostringstream text;
  text << file.rdbuf();
  return load_string(text.str(), path.string());
}

}  // namespace crocoddyl_toml
