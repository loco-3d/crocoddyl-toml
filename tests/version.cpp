#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <toml++/toml.hpp>

TEST_CASE("toml++ is linked") {
  // Fails to link unless toml_impl.cpp or a compiled toml++ provides it.
  const auto table = toml::parse("format = 1");
  CHECK(table["format"].value<int>() == 1);
}
