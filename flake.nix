{
  description = "PlatformIO with VSCodium";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };

      platformioVsix = pkgs.fetchurl {
        url = "https://marketplace.visualstudio.com/_apis/public/gallery/publishers/platformio/vsextensions/platformio-ide/3.3.4/vspackage?targetPlatform=linux-x64";
        hash = "sha256-Ri5TZDxSsW1cW33Rh+l/5Fxl23MNzFEjcFGLDx/xzT8=";
      };

      patchedPlatformioExtension = pkgs.stdenvNoCC.mkDerivation {
        pname = "platformio-ide-vsix";
        version = "3.3.4";
        src = platformioVsix;

        nativeBuildInputs = with pkgs; [
          gzip
          unzip
          zip
          jq
        ];

        dontUnpack = true;

        installPhase = ''
          mkdir -p "$TMPDIR/unpacked" "$out"
          gzip -dc "$src" > "$TMPDIR/extension.zip"
          unzip -q "$TMPDIR/extension.zip" -d "$TMPDIR/unpacked"

          manifest="$TMPDIR/unpacked/extension/package.json"
          jq '.extensionDependencies = []' "$manifest" > "$manifest.tmp"
          mv "$manifest.tmp" "$manifest"

          cd "$TMPDIR/unpacked"
          ${pkgs.zip}/bin/zip -qr "$out/platformio-ide.vsix" .
        '';
      };

      platformioPython = pkgs.python3.withPackages (ps: [
        ps.platformio
      ]);

      pioPkg = pkgs.platformio;

      fhs = pkgs.buildFHSEnv {
        name = "platformio-vscodium";

        targetPkgs =
          pkgs: with pkgs; [
            vscodium
            pioPkg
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
            stdenv.cc.cc.lib
            zsh
          ];

        profile = ''
          export PATH="${pioPkg}/bin:$PATH"
        '';

        runScript = "bash";
      };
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
      packages.${system}.platformio-vsix = patchedPlatformioExtension;
    };
}
