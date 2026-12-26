# FFmpeg

These are libraries from the [FFmpeg](https://ffmpeg.org) project, used under the GNU Lesser General Public License, version 2.1 or later. FFmpeg is owned by its contributors, not by this project. The licence text is in `COPYING.LGPLv2.1`.

- **Source:** the complete, unmodified source is in `ffmpeg-19653953bc.tar.xz` (FFmpeg commit `19653953bcd66b582377f0efd3a326758beeb444`).
- **Rebuilding:** extract the archive and run `build.bat <FFmpeg source folder>`. This replaces the libraries in this folder. It needs Visual Studio, and MSYS2 with `make`, `nasm`, `diffutils`, `pkgconf` and `mingw-w64-ucrt-x86_64-meson`. If MSYS2 isn't in `C:\msys64`, set the variable `MSYS2` to its folder first. The configure options are in `build.sh`.
- **dav1d:** AV1 movies are decoded by [dav1d](https://code.videolan.org/videolan/dav1d) 1.6.0, which is under the BSD 2-Clause licence in `COPYING.dav1d`. `build.bat` builds it from `dav1d-1.6.0.tar.xz`.
- **Relinking:** the libraries are linked statically. To use a modified FFmpeg, rebuild it and then build the game from its source.
