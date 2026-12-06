@echo off
setlocal EnableExtensions
cd /d "%~dp0"
title DeeSpeaker Array - Automatic VST3 Builder

echo ======================================================
echo  DEESPEAKER ARRAY - AUTOMATIC WINDOWS BUILD
 echo ======================================================
echo.
echo This will install the free build tools needed to make
 echo your VST3. Visual Studio Build Tools is a large download.
echo Windows may ask for administrator permission.
echo.
pause

where winget >nul 2>nul
if errorlevel 1 (
  echo ERROR: winget is not available on this Windows installation.
  echo Install or update "App Installer" from the Microsoft Store,
  echo then run this file again.
  pause
  exit /b 1
)

echo [1/4] Installing Git...
winget install --id Git.Git -e --silent --accept-package-agreements --accept-source-agreements
if errorlevel 1 echo Git installation returned a warning; continuing...

echo [2/4] Installing CMake...
winget install --id Kitware.CMake -e --silent --accept-package-agreements --accept-source-agreements
if errorlevel 1 echo CMake installation returned a warning; continuing...

echo [3/4] Installing Microsoft C++ Build Tools...
winget install --id Microsoft.VisualStudio.2022.BuildTools -e --silent --accept-package-agreements --accept-source-agreements --override "--wait --quiet --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
if errorlevel 1 (
  echo ERROR: Visual Studio Build Tools installation failed.
  echo You can rerun this script after checking the installer.
  pause
  exit /b 1
)

rem Refresh common install locations in this process.
set "PATH=%ProgramFiles%\CMake\bin;%ProgramFiles%\Git\cmd;%ProgramFiles%\Git\bin;%PATH%"
if not exist "%ProgramFiles%\CMake\bin\cmake.exe" (
  echo ERROR: CMake was not found after installation.
  echo Restart Windows and run this file again.
  pause
  exit /b 1
)
if not exist "%ProgramFiles%\Git\cmd\git.exe" (
  echo ERROR: Git was not found after installation.
  echo Restart Windows and run this file again.
  pause
  exit /b 1
)

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo ERROR: Visual Studio installer was not found.
  pause
  exit /b 1
)
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT (
  echo ERROR: C++ Build Tools were not detected.
  pause
  exit /b 1
)
if not exist "%VSROOT%\Common7\Tools\VsDevCmd.bat" (
  echo ERROR: Visual Studio developer environment is missing.
  pause
  exit /b 1
)

 echo [4/4] Downloading JUCE and compiling the VST3...
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 (
  echo ERROR: Could not initialize the Visual Studio compiler.
  pause
  exit /b 1
)

"%ProgramFiles%\CMake\bin\cmake.exe" -S . -B build -A x64 -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto build_failed
"%ProgramFiles%\CMake\bin\cmake.exe" --build build --config Release --target DeeSpeakerArray_VST3
if errorlevel 1 goto build_failed

echo.
echo Build completed. Looking for the VST3 bundle...
set "PLUGIN=build\DeeSpeakerArray_artefacts\Release\VST3\DeeSpeaker Array.vst3"
if not exist "%PLUGIN%" (
  echo ERROR: Build finished but the expected VST3 bundle was not found.
  echo Check the build folder manually.
  pause
  exit /b 1
)
if not exist "%CommonProgramFiles%\VST3" mkdir "%CommonProgramFiles%\VST3"
if exist "%CommonProgramFiles%\VST3\DeeSpeaker Array.vst3" rmdir /s /q "%CommonProgramFiles%\VST3\DeeSpeaker Array.vst3"
xcopy "%PLUGIN%" "%CommonProgramFiles%\VST3\DeeSpeaker Array.vst3\" /E /I /H /Y >nul

echo.
echo SUCCESS: DeeSpeaker Array was copied to the system VST3 folder.
echo Restart Ableton Live and rescan VST3 plug-ins.
echo.
pause
exit /b 0

:build_failed
echo.
echo BUILD FAILED. The error above should indicate what is missing.
echo You can send a screenshot of this window for troubleshooting.
pause
exit /b 1
