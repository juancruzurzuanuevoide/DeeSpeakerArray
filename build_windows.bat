@echo off
setlocal
where cmake >nul 2>nul || (echo CMake 3.22+ was not found. & pause & exit /b 1)
where git >nul 2>nul || (echo Git was not found. Install Git for Windows. & pause & exit /b 1)
cmake -S . -B build -A x64 -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (echo CMake configure failed. & pause & exit /b 1)
cmake --build build --config Release --target DeeSpeakerArray_VST3
if errorlevel 1 (echo Build failed. & pause & exit /b 1)
echo.
echo Build finished. Look in build\DeeSpeakerArray_artefacts\Release\VST3\
pause
