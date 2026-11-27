@echo off
setlocal

cd /d "%~dp0"
@echo off
setlocal enabledelayedexpansion

set "ROOT=%~dp0"
if "%ROOT:~-1%"=="\" set "ROOT=%ROOT:~0,-1%"
cd /d "%ROOT%"

if not defined VULKAN_SDK (
    echo ERROR: VULKAN_SDK is not set.
    echo Please install the Vulkan SDK.
    exit /b 1
)

set SOURCES_C=
for /r "%ROOT%" %%f in (*.c) do (
    echo %%f | findstr /i /c:"\builds\" >nul
    if errorlevel 1 set SOURCES_C=!SOURCES_C! "%%f"
)

set "LIBS=vulkan-1.lib SDL3.lib user32.lib gdi32.lib shell32.lib"

if not exist builds mkdir builds
pushd builds

cl /nologo /MD /Zi ^
    /I "%ROOT%" ^
    /I "%ROOT%\vulkan_backend" ^
    /I "%ROOT%\includes" ^
    /I "%VULKAN_SDK%\Include" ^
    !SOURCES_C! ^
    %LIBS% ^
    /Fe:program.exe ^
    /link ^
    /LIBPATH:"%VULKAN_SDK%\Lib" ^
    /LIBPATH:"%ROOT%\libs"

if errorlevel 1 (
    echo BUILD FAILED
    popd
    exit /b 1
)

if exist "%ROOT%\libs\SDL3.dll" copy /y "%ROOT%\libs\SDL3.dll" . >nul

echo BUILD SUCCESSFUL
popd
