{
  description = "Optimal control problem descriptions in TOML for crocoddyl";

  inputs.gepetto.url = "github:gepetto/nix";

  # crocoddyl-toml is not in gepetto/nix yet, so mkFlakoboros cannot override it:
  # `packages` adds it from the local recipe instead (src = this checkout).
  outputs =
    inputs:
    inputs.gepetto.lib.mkFlakoboros inputs (
      { ... }:
      {
        packages.crocoddyl-toml = ./nix/package.nix;
      }
    );
}
