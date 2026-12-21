// A library adding its own type (tests/downstream/), as another project
// does: crocoddyl_toml_add_types generates its struct, parser, registration
// and editor schema, and the library writes the build function.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <crocoddyl/core/costs/cost-sum.hpp>
#include <crocoddyl/core/costs/residual.hpp>
#include <crocoddyl/core/integrator/euler.hpp>
#include <crocoddyl/multibody/actions/free-fwddyn.hpp>
#include <crocoddyl/multibody/residuals/com-position.hpp>
#include <fstream>
#include <sstream>
#include <string>

#include "crocoddyl-toml/build.hpp"
#include "crocoddyl-toml/detail/parse.hpp"
#include "crocoddyl-toml/document.hpp"
#include "downstream/types.hpp"
#include "robot.hpp"

using namespace crocoddyl_toml;

TEST_CASE("a file uses a type once its library has registered it") {
  const std::string file = TEST_FILES_DIR "/downstream.toml";
  CHECK_THROWS_AS(load_file(file), ParseError);

  downstream::register_downstream_types();
  const Document document = load_file(file);
  const BuildContext context{test::panda(), nullptr, nullptr};
  const auto model = build_model(document, "running", context, 0.01);

  auto euler =
      std::dynamic_pointer_cast<crocoddyl::IntegratedActionModelEuler>(model);
  REQUIRE(euler != nullptr);
#if CROCODDYL_TOML_DYNAMICS_MODEL
  // free_fwd is a dynamics model: the integrator holds the costs.
  const auto& costs = euler->get_costs();
#else
  auto free_fwd = std::dynamic_pointer_cast<
      crocoddyl::DifferentialActionModelFreeFwdDynamics>(
      euler->get_differential());
  REQUIRE(free_fwd != nullptr);
  const auto& costs = free_fwd->get_costs();
#endif
  const auto& item = costs->get_costs().at("com");
  CHECK(item->weight == 2.0);
  auto cost =
      std::dynamic_pointer_cast<crocoddyl::CostModelResidual>(item->cost);
  REQUIRE(cost != nullptr);
  auto com = std::dynamic_pointer_cast<crocoddyl::ResidualModelCoMPosition>(
      cost->get_residual());
  REQUIRE(com != nullptr);
  CHECK(com->get_reference().isApprox(Eigen::Vector3d(0.1, 0.0, 0.5)));
}

TEST_CASE("a dynamics type returning a differential action model builds") {
  downstream::register_downstream_types();
  const Document document = load_string(
      "format = 1\n[models.m]\n"
      "dynamics = { type = \"differential_free_fwd\" }\n"
      "integrator = { type = \"euler\", with_cost_residual = false }\n"
      "actuation = { type = \"full\" }\n"
      "[models.m.costs.x]\nresidual = { type = \"state\" }\n",
      "test.toml");
  const BuildContext context{test::panda(), nullptr, nullptr};
  const auto model = build_model(document, "m", context, 0.01);
  auto euler =
      std::dynamic_pointer_cast<crocoddyl::IntegratedActionModelEuler>(model);
  REQUIRE(euler != nullptr);
  auto differential = std::dynamic_pointer_cast<
      crocoddyl::DifferentialActionModelFreeFwdDynamics>(
      euler->get_differential());
  REQUIRE(differential != nullptr);
  CHECK(differential->get_costs()->get_costs().count("x") == 1);
}

TEST_CASE("registering the same name twice throws") {
  downstream::register_downstream_types();
  CHECK_NOTHROW(downstream::register_downstream_types());
  CHECK_THROWS_WITH_AS(
      detail::register_type(
          "residual", "com_position",
          &detail::parse_as<downstream::ComPositionResidualSpec>,
          detail::erase_build<downstream::ComPositionResidualSpec,
                              crocoddyl::ResidualModelAbstract, ResidualArgs>(
              &downstream::build)),
      "crocoddyl-toml: the residual type \"com_position\" is registered twice",
      std::logic_error);
}

TEST_CASE("the editor schema knows the built-in and the downstream types") {
  std::ifstream in(DOWNSTREAM_EDITOR_SCHEMA);
  REQUIRE(in);
  std::stringstream text;
  text << in.rdbuf();
  CHECK(text.str().find("\"com_position\"") != std::string::npos);
  CHECK(text.str().find("\"frame_placement\"") != std::string::npos);
}
