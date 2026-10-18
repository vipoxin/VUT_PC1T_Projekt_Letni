{
  pkgs ? import <nixpkgs> { },
}:

pkgs.mkShell {
  # Tools (executables) needed for the build process
  nativeBuildInputs = with pkgs.buildPackages; [
    meson
    gcc
    ninja
    pkg-config
    gmp
  ];

  # Libraries that provide headers and .pc files via pkg-config
  buildInputs = [
    pkgs.gcc
    pkgs.gmp
  ];
}
