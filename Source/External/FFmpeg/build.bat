@echo off
rem Builds the FFmpeg libraries. Needs Visual Studio with C++, and MSYS2 with: pacman -S make nasm diffutils pkgconf mingw-w64-ucrt-x86_64-meson
rem Usage: build.bat <FFmpeg source folder>
rem If MSYS2 is not in C:\msys64, set the variable MSYS2 to its folder first.
setlocal

if "%~1"=="" (
	echo Usage: build.bat ^<FFmpeg source folder^>
	exit /b 1
)

if "%MSYS2%"=="" set MSYS2=C:\msys64

if not exist "%MSYS2%\usr\bin\bash.exe" (
	echo MSYS2 was not found in "%MSYS2%". Install it, or set the variable MSYS2 to its folder.
	exit /b 1
)

for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -prerelease -property installationPath`) do set VS=%%i

call "%VS%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1

set MSYSTEM=MSYS
set MSYS2_PATH_TYPE=inherit
set CHERE_INVOKING=1

"%MSYS2%\usr\bin\bash.exe" -l "%~dp0build.sh" "%~1"
