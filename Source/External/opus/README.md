# Opus

These are libraries from the [Opus](https://opus-codec.org) project, used under the BSD 3-Clause licence in `COPYING`. `LICENSE_PLEASE_READ.txt` has the patent licences.

- **Source:** version `1.6.1-139-g02ba31e1`, which is commit `02ba31e11009478dfde4a0604f2e56a8cefd7548` of https://github.com/xiph/opus.
- **Rebuilding:** clone the repository, check out the commit and run `build.bat <opus source folder>`. This replaces the libraries and headers in this folder. It needs Visual Studio with the C++ CMake tools. The CMake options are in `build.bat`.
- **Runtime:** the libraries use the DLL version of the C runtime (`/MD`, and `/MDd` for Debug), like the game.
- **CPU:** the libraries need AVX2, like the game.
