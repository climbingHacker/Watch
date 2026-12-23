{
  description = "PlatformIO with VSCodium";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };

      platformioPython = pkgs.python3.withPackages (ps: [
        ps.platformio
      ]);

      pioPkg = pkgs.platformio;

        profile = ''
          export PATH="${pioPkg}/bin:$PATH"
        '';

        runScript = "zsh";
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [
          vscodium
          platformio
          python3
          git
          curl
          unzip
          zip
          gnumake
          gcc
          gdb
          libusb1
          openssl
          zlib
          ncurses
        ];

        shellHook = ''
          export PLATFORMIO_CORE_DIR="$PWD/.platformio"
        '';
      };
    };
}
