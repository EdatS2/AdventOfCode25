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
      languages.cplusplus.enable = true;
      devShells = forSystem (system:
        let 
            pkgs = import nixpkgs { inherit system; }; 
        in
        {
            default = pkgs.mkShell.override{stdenv = pkgs.libcxxStdenv;
            } {
                nativeBuildInputs = with pkgs; [
                    (lib.hiPrio llvmPackages_21.clang-tools)
                    cmake
                    gdb
                ];
                # buildInputs = with pkgs; [
                #     libcxx
                #     libc
                # ];
            };
        }
        );
    };
}

