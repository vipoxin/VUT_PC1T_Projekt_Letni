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
### Installation steps.
- You should have already installed Visual Studio (Community edition is enough).
- Install Meson and Ninja.
  -  Navigate to [Meson's release page](https://github.com/mesonbuild/meson/releases)
  -  Download and run `.msi` installer below the (latest release, eg. `meson-{VERSION}-64.msi`), it packs both programs.
  -  Installer should appear, if Windows Defender complains, dismiss it, Meson's code is open, free to audit by anyone including **YOU**.
  -  Proceed with installation without changing the defaults (It should not be an issue if you do, but we cannot guarantee it will work as expected).
  -  Accept the UAC prompt, needed for adding Meson to the `PATH` and for `Program Files` access.
  - Here is a video demonstrating steps above.
  - verify the installation succeeded by opening terminal and typing `meson` _ENTER_ `ninja`, both commnds should return an error, that is expected.

https://github.com/user-attachments/assets/f68cd8ff-3351-4e40-a092-9b24bf820835





# Building release
- `meson setup build --buildtype=release`
- if meson throws no errors, proceeed with next action, otherwise check if libraries, C++ compiler, linker etc... are present, meson errors are usually very obvious about the shortcoming.
- `cd build && meson compile`

# Run release (after building)
- `./projekt`
