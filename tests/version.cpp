#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <string_view>
#include <toml++/toml.hpp>

#include "crocoddyl-toml/config.hpp"

TEST_CASE("the generated config header has the project version") {
  CHECK(std::string_view(CROCODDYL_TOML_VERSION) == "0.0.1");
}

TEST_CASE("toml++ is linked") {
  // Fails to link unless toml_impl.cpp or a compiled toml++ provides it.
  const auto table = toml::parse("format = 1");
  CHECK(table["format"].value<int>() == 1);
}
