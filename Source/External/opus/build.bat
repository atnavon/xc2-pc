@echo off
setlocal

if "%~1"=="" (
	echo Usage: build.bat ^<opus source folder^>
	exit /b 1
)

set SOURCE=%~f1
set EXTERNAL=%~dp0

if not exist "%SOURCE%\CMakeLists.txt" (
	echo opus was not found in "%SOURCE%".
	exit /b 1
)

for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -prerelease -property installationPath`) do set VS=%%i

call "%VS%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1

cmake -S "%SOURCE%" -B "%SOURCE%\build" -G "Ninja Multi-Config" --fresh -DCMAKE_C_COMPILER=cl -DCMAKE_POLICY_DEFAULT_CMP0141=NEW -DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT="" -DCMAKE_MSVC_RUNTIME_LIBRARY="MultiThreaded$<$<CONFIG:Debug>:Debug>DLL" -DOPUS_BUILD_SHARED_LIBRARY=OFF -DOPUS_STATIC_RUNTIME=OFF -DOPUS_X86_PRESUME_SSE4_1=ON -DOPUS_X86_PRESUME_AVX2=ON || exit /b 1

for %%c in (Debug Release) do (
	cmake --build "%SOURCE%\build" --config %%c || exit /b 1
	cmake --install "%SOURCE%\build" --config %%c --prefix "%SOURCE%\build\install\%%c" || exit /b 1
	copy /y "%SOURCE%\build\install\%%c\lib\*.lib" "%EXTERNAL%lib\%%c\" || exit /b 1
)

copy /y "%SOURCE%\build\install\Release\include\opus\*.h" "%EXTERNAL%include\" || exit /b 1

echo Done, the libraries are in "%EXTERNAL%lib"
