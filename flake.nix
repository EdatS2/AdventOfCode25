{
  description = "Flake for building Project linking LLD ";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
  inputs.systems.url = "github:nix-systems/default";

  outputs =
  {nixpkgs, ...}:
  let
      # could probably add more, maybe throwing riscV in there would just work
      supportedSystems = [ "x86_64-linux" "aarch64-linux"];
      forSystem = nixpkgs.lib.genAttrs supportedSystems;
    in 
    {
      devShells = forSystem (system:
        let 
            pkgs = import nixpkgs { inherit system; }; 
        in
        {
            default = pkgs.mkShell.override {stdenv =
            pkgs.clangStdenv;} {
                packages = with pkgs; [
                    clang-tools
                    cmake
                ];
                buildInputs = with pkgs; [
                    libcxx
                ];
            };
        }
        );
    };
}

