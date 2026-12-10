@echo off
rem build.cmd: builds HG.exe (64-bit, Release) and, when a game folder is given, copies it there as HG.EXE.
rem
rem   build.cmd                      build only: build\src\launcher\Release\HG.exe
rem   build.cmd "D:\Games\HeavyGear" build, then copy HG.exe to D:\Games\HeavyGear\HG.EXE
rem
rem Needs Visual Studio 2022 or its Build Tools (C++ workload) and CMake 3.21 or newer. The first
rem configure downloads SDL3, so it needs an internet connection.
setlocal
cd /d "%~dp0"
set "GAME=%~1"

if not defined GAME goto :gameok
if exist "%GAME%\" goto :gameok
echo ERROR: the game folder "%GAME%" does not exist.
exit /b 1
:gameok

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" goto :havevswhere
echo ERROR: vswhere.exe not found. Install Visual Studio 2022 or the Build Tools for Visual Studio 2022
echo with the "Desktop development with C++" workload.
exit /b 1
:havevswhere

set "VSDIR="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if defined VSDIR goto :havevs
echo ERROR: no Visual Studio installation with the C++ tools was found.
echo Add the "Desktop development with C++" workload in the Visual Studio Installer.
exit /b 1
:havevs

if exist "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" goto :havevcvars
echo ERROR: "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" is missing.
exit /b 1
:havevcvars

echo Setting up the 64-bit compiler
call "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul
if errorlevel 1 (
    echo ERROR: vcvarsall.bat x64 failed.
    exit /b 1
)

where cmake >nul 2>&1
if errorlevel 1 (
    echo ERROR: cmake was not found. Install CMake 3.21 or newer, or the "C++ CMake tools for Windows"
    echo component of Visual Studio.
    exit /b 1
)

if exist build\CMakeCache.txt goto :configured
echo Configuring - the first time this downloads SDL3
cmake -S . -B build
if errorlevel 1 (
    echo ERROR: the configure step failed.
    exit /b 1
)
:configured

echo Compiling
cmake --build build --config Release
if errorlevel 1 (
    echo ERROR: the build failed.
    exit /b 1
)

if not exist build\src\launcher\Release\HG.exe (
    echo ERROR: the build ended without build\src\launcher\Release\HG.exe.
    exit /b 1
)
echo Built build\src\launcher\Release\HG.exe

if not defined GAME goto :done
copy /y build\src\launcher\Release\HG.exe "%GAME%\HG.EXE" >nul
if errorlevel 1 (
    echo ERROR: could not copy HG.exe to "%GAME%\HG.EXE". Is the game running?
    exit /b 1
)
echo Copied to "%GAME%\HG.EXE"

:done
endlocal
exit /b 0
