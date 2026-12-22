{
    description = "can_xml c++ development environment";
    inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
    outputs = { self, ... } @ inputs:
    let
        supportedSystems = [
            "x86_64-linux"
            "aarch64-linux"
            "aarch64-darwin"
        ];
        forEachSupportedSystem =
        f: inputs.nixpkgs.lib.genAttrs supportedSystems (
            system: f {
                inherit system;
                pkgs = import inputs.nixpkgs { inherit system; };
            }
        );
    in {
        devShells = forEachSupportedSystem (
            { pkgs, system }: {
                default = pkgs.mkShell.override {
                } {
                    packages = with pkgs; [
                        clang-tools
                        cmake
                        tinyxml2
                    ] ++ lib.optionals (!stdenv.hostPlatform.isDarwin) [ gdb ];
                };
            }
        );
    };
}
