{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.11";

  outputs = {nixpkgs, ...}: let
    forAllSystems = nixpkgs.lib.genAttrs ["x86_64-linux" "aarch64-linux"];
  in {
    devShells = forAllSystems (system: let
      pkgs = nixpkgs.legacyPackages.${system};
    in {
      # clangStdenv sets CC/CXX to clang, and cmake's setup hook puts every
      # buildInput on CMAKE_PREFIX_PATH, so find_package(GTest) just works.
      default = pkgs.mkShell.override {stdenv = pkgs.clangStdenv;} {
        # Debug builds use -O0, where _FORTIFY_SOURCE only produces a warning -
        # and -Werror turns that warning into a failed build.
        hardeningDisable = ["fortify"];
        nativeBuildInputs = with pkgs; [
          clang-tools
          cmake
          gdb
          ninja
        ];
        buildInputs = [pkgs.gtest];
      };
    });
  };
}
