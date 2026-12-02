{
  description = "Mousse dev shell";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        hardeningDisable = [ "fortify" ];

        CPATH = "${pkgs.libdecor.dev}/include/libdecor-0";

        # Tools that run on the host
        nativeBuildInputs = with pkgs; [
          clang          # clang / clang++ (wrapped)
          clang-tools    # clangd, clang-format
          lldb           # debugger (CodeLLDB in Zed)
          pkg-config
          wayland-scanner
        ];

        buildInputs = with pkgs; [
          wayland
          wayland-protocols
          libdecor
          libxkbcommon
          vulkan-loader
          vulkan-headers
          vulkan-validation-layers
        ];

        LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [ pkgs.vulkan-loader ];

        shellHook = ''
          echo "clangd: $(command -v clangd || echo NOT FOUND)"
        '';
      };
    };
}
