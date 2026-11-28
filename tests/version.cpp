#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "crocoddyl-toml/version.hpp"

#include <doctest/doctest.h>

#include <toml++/toml.hpp>

TEST_CASE("version is major.minor.patch") {
  CHECK(crocoddyl_toml::version() == "0.0.0");
}

TEST_CASE("toml++ is linked from toml_impl.cpp") {
  // Fails to link unless the library provides toml++'s implementation.
  const auto table = toml::parse("format = 1");
  CHECK(table["format"].value<int>() == 1);
}
