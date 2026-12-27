# zlib-ng

These are libraries from the [zlib-ng](https://github.com/zlib-ng/zlib-ng) project, used under the zlib licence in `LICENSE.md`.

- **Source:** version `2.3.3`, which is the tag `2.3.3` (commit `12731092979c6d07f42da27da673a9f6c7b13586`) of https://github.com/zlib-ng/zlib-ng.
- **Rebuilding:** clone the repository, check out the tag and run `build.bat <zlib-ng source folder>`. This replaces the libraries and headers in this folder. It needs Visual Studio with the C++ CMake tools. The CMake options are in `build.bat`.
- **Runtime:** the libraries use the DLL version of the C runtime (`/MD`, and `/MDd` for Debug), like the game.
