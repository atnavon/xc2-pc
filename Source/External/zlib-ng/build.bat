@echo off
setlocal

if "%~1"=="" (
	echo Usage: build.bat ^<zlib-ng source folder^>
	exit /b 1
)

set SOURCE=%~f1
set EXTERNAL=%~dp0

if not exist "%SOURCE%\CMakeLists.txt" (
	echo zlib-ng was not found in "%SOURCE%".
	exit /b 1
)

for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -prerelease -property installationPath`) do set VS=%%i

call "%VS%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1

cmake -S "%SOURCE%" -B "%SOURCE%\build" -G "Ninja Multi-Config" --fresh -DCMAKE_C_COMPILER=cl -DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT="" -DCMAKE_MSVC_RUNTIME_LIBRARY="MultiThreaded$<$<CONFIG:Debug>:Debug>DLL" -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF || exit /b 1

for %%c in (Debug Release) do (
	cmake --build "%SOURCE%\build" --config %%c || exit /b 1
	cmake --install "%SOURCE%\build" --config %%c --prefix "%SOURCE%\build\install\%%c" || exit /b 1
	copy /y "%SOURCE%\build\install\%%c\lib\*.lib" "%EXTERNAL%lib\%%c\" || exit /b 1
)

copy /y "%SOURCE%\build\install\Release\include\*.h" "%EXTERNAL%include\" || exit /b 1

echo Done, the libraries are in "%EXTERNAL%lib"
