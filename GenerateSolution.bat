@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1

set "vswhere=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%vswhere%" (
    echo [ERROR] vswhere.exe not found. Install Visual Studio Installer.
    goto :failed
)

call :detect 2022 17 18 21
if not errorlevel 1 goto :generate
call :detect 2019 16 17 20
if not errorlevel 1 goto :generate
echo [ERROR] No compatible Visual Studio and CMake combination found.
echo Install Desktop development with C++ and C++ CMake tools for Windows.
echo VS 2022 requires CMake 3.21 or later. VS 2019 requires 3.20 or later.
goto :failed

:detect
set "vsdir="
pushd "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer" || exit /b 1
for /f "usebackq delims=" %%I in (`vswhere.exe -latest -version "[%2,%3)" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "vsdir=%%I"
popd
if not defined vsdir exit /b 1
set "preset=vs%1-x64"
set "cmakeExe=%vsdir%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if exist "%cmakeExe%" (
    call :checkVersion %4
    if not errorlevel 1 exit /b 0
)
set "cmakeExe="
for %%I in (cmake.exe) do set "cmakeExe=%%~$PATH:I"
if not defined cmakeExe exit /b 1
call :checkVersion %4
exit /b %errorlevel%

:checkVersion
for /f "tokens=3,4 delims=. " %%A in ('call "%cmakeExe%" --version') do (
    if %%A GTR 3 exit /b 0
    if %%A EQU 3 if %%B GEQ %1 exit /b 0
    exit /b 1
)
exit /b 1

:generate
echo [INFO] Using %preset%
echo [INFO] CMake: "%cmakeExe%"
"%cmakeExe%" --preset "%preset%"
if errorlevel 1 goto :failed
set "solution=%CD%\build\%preset%\ToolpathSolverEngine.sln"
if not exist "%solution%" goto :failed
echo [OK] "%solution%"
popd
exit /b 0

:failed
echo [ERROR] Solution generation failed.
if not defined CI pause
popd
exit /b 1
