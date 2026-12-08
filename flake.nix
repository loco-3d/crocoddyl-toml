{
  description = "Optimal control problem descriptions in TOML for crocoddyl";

  inputs.gepetto.url = "github:gepetto/nix";

  outputs =
    inputs:
    inputs.gepetto.lib.mkFlakoboros inputs (
      { lib, ... }:
      {
        overrideAttrs.crocoddyl-toml = {
          src = lib.fileset.toSource {
            root = ./.;
            fileset = lib.fileset.unions [
              ./CMakeLists.txt
              ./cmake
              ./examples
              ./include
              ./package.xml
              ./schemas
              ./src
              ./tests
            ];
          };
        };
      }
    );
}
