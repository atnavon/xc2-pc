#!/bin/bash
# Builds the FFmpeg libraries. Run it through build.bat, which sets up Visual Studio and MSYS2.
# Usage: build.sh <FFmpeg source folder>

set -e

# The commit that the libraries in this folder were built from.
commit=19653953bc
# The dav1d release, built from the archive in this folder.
dav1d=dav1d-1.6.0

external=$(cd "$(dirname "$0")" && pwd)
source=$(cd "$1" && pwd)

if [ "$(git -C "$source" rev-parse --short=10 HEAD 2>/dev/null || echo $commit)" != "$commit" ]; then
	echo "Warning: the source is not at commit $commit"
fi

options=(
	--toolchain=msvc
	--arch=x86_64
	--enable-x86asm
	--enable-asm
	--disable-shared
	--enable-static
	--enable-stripping
	--enable-small
	--disable-programs
	--disable-doc
	--disable-avdevice
	--disable-network
	--disable-devices
	--disable-filters
	--enable-filter=aresample
	--disable-protocols
	--enable-protocol=file
	--disable-bsfs
	--enable-bsf=vp9_metadata
	--enable-bsf=vp9_raw_reorder
	--enable-bsf=vp9_superframe
	--enable-bsf=vp9_superframe_split
	--disable-muxers
	--disable-demuxers
	--enable-demuxer=matroska
	--disable-parsers
	--enable-parser=av1
	--enable-parser=vp9
	--enable-parser=vorbis
	--disable-hwaccels
	--disable-encoders
	--disable-decoders
	--enable-libdav1d
	--enable-decoder=libdav1d
	--enable-decoder=vp9
	--enable-decoder=vorbis
	--disable-dxva2
	--disable-d3d11va
	--disable-d3d12va
	--disable-schannel
	--disable-mediafoundation
)

dav1d_options=(
	--buildtype=release
	--default-library=static
	--libdir=lib
	-Denable_tools=false
	-Denable_tests=false
	-Dxxhash_muxer=disabled
)

build() {
	(
		# MSYS2 has its own link.exe, which would be found before the one of Visual Studio.
		export PATH="$(dirname "$(command -v cl)"):$PATH" CC=cl NINJA="$(cygpath -m /ucrt64/bin/ninja.exe)"

		/ucrt64/bin/meson setup "$(cygpath -m "$source/build/obj/$dav1d-$1")" "$(cygpath -m "$source/build/$dav1d")" --prefix="$(cygpath -m "$source/build/$dav1d-$1")" "${dav1d_options[@]}" -Db_vscrt="$3" --wipe
		/ucrt64/bin/meson install -C "$(cygpath -m "$source/build/obj/$dav1d-$1")"
	)
	mv "$source/build/$dav1d-$1/lib/libdav1d.a" "$source/build/$dav1d-$1/lib/dav1d.lib"
	export PKG_CONFIG_LIBDIR="$source/build/$dav1d-$1/lib/pkgconfig"

	mkdir -p "$source/build/obj/$1"
	cd "$source/build/obj/$1"

	"$source/configure" --prefix="$source/build/$1" "${options[@]}" --extra-cflags="$2"
	make -j"$(nproc)"
	make install
}

mkdir -p "$source/build/obj"
tar -xf "$external/$dav1d.tar.xz" -C "$source/build"

build Debug -MDd mdd > "$source/build-debug.log" 2>&1 &
debug=$!
build Release -MD md > "$source/build-release.log" 2>&1 &
release=$!

wait $debug || { echo "The debug build failed, see build-debug.log"; exit 1; }
wait $release || { echo "The release build failed, see build-release.log"; exit 1; }

rm -rf "${external:?}/include"
cp -r "$source/build/Release/include" "$external/include"
find "$external/include" -name "*.h" -exec sed -i 's/$/\r/' {} +

for configuration in Debug Release; do
	cp "$source/build/$configuration/lib/"*.lib "$external/lib/$configuration/"
	cp "$source/build/$dav1d-$configuration/lib/dav1d.lib" "$external/lib/$configuration/"
done

echo "Done, the libraries are in $external"
