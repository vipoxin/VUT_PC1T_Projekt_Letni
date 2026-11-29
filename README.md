# VUT_PC1T_Projekt_Letni

Příkazy spouštějte ve složce projektu. První sestavení vyžaduje internet.

## Linux

Potřebujete Git, Python 3.10+ a nové GCC nebo Clang. Použijte bash nebo zsh.

```sh
. ./setup.sh
meson setup build --buildtype=release
meson compile -C build
./build/projekt
```

## macOS

Potřebujete Python 3.10+ a Xcode Command Line Tools 16+ (`xcode-select --install`).

```sh
. ./setup.sh
meson setup build --buildtype=release
meson compile -C build
./build/projekt
```

## Windows

Potřebujete Git, Python 3.10+ a Visual Studio s komponentou **Vývoj desktopových aplikací pomocí C++**. Spusťte v PowerShellu:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
. .\setup.ps1
meson setup build --buildtype=release
meson compile -C build
.\build\projekt.exe
```
