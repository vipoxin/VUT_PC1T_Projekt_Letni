# Reasonable assumptions about the host computer/os

What you need to start off is, a C++ compiler, ideally `GCC`, we shall make it compatible with `MSVC` as well, given there still exists quite a lot of users who do not use FREE or at least reasonably **POSIX**ey system. 

This project builds with `meson`, one of the least insane build systems that actually does work and does not look like monkey was left alone with a keyboard composed entirely of just `$` `(` `)` `CAPS LOCK` `:` keys.

# Prerequisites
all of the packages above are availible in MacOS via [Brew](brew.sh) and on Linux via your package manager.
```sh
meson
ninja
gmp
```
- [Meson/Ninja](https://mesonbuild.com/Getting-meson.html)
- [GMP](https://gmplib.org/#DOWNLOAD)
## Windows
//TODO - via https://mesonbuild.com/Wrap-dependency-system-manual.html


# Building release
- `meson setup build --buildtype=release`
- if meson throws no errors, proceeed with next action, otherwise check if libraries, C++ compiler, linker etc... are present, meson errors are usually very obvious about the shortcoming.
- `cd build && meson compile`

# Run release (after building)
- `./projekt`
