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

        packages = with pkgs; [
          # Toolchain
          clang          # clang / clang++ (wrapped)
          clang-tools    # clangd, clang-format
          lldb           # debugger (CodeLLDB in Zed)
          pkg-config

          # Wayland
          wayland
          wayland-protocols
          wayland-scanner
          libxkbcommon

          # Vulkan
          vulkan-loader
          vulkan-headers
          vulkan-validation-layers
        ];

        # Vulkan loader must be found at runtime
        LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [ pkgs.vulkan-loader ];

        shellHook = ''
                  echo "clangd: $(command -v clangd || echo NOT FOUND)"
                '';
      };
    };
}
